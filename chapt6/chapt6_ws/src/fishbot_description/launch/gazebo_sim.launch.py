import os
from launch import LaunchDescription
from launch.actions import ExecuteProcess
from launch.substitutions import Command
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():
    robot_name = 'fishbot'
    package_name = 'fishbot_description'

    # 路径定义
    pkg_share = FindPackageShare(package=package_name).find(package_name)
    urdf_xacro_path = os.path.join(pkg_share, 'urdf/fishbot/fishbot.urdf.xacro')
    world_path = os.path.join(pkg_share, 'world', 'fishbot.world')
    rviz_config = os.path.join(pkg_share, 'config/rviz/urdf_gazebo.rviz')

    # 展开XACRO → robot_description（添加TF发布频率，稳定解析）
    robot_description_content = Command(['xacro ', urdf_xacro_path])
    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='screen',
        parameters=[
            {
                'use_sim_time': True,
                'robot_description': robot_description_content,
                'publish_frequency': 30.0
            }
        ]
    )

    # 修正：删除错误的-o JointControlPlugin参数，解决插件找不到报错
    start_gazebo_cmd = ExecuteProcess(
        cmd=[
            'gazebo', '--verbose', world_path,
            '-s', 'libgazebo_ros_init.so',
            '-s', 'libgazebo_ros_factory.so'
        ],
        output='screen'
    )

    # 生成机器人：悬空5cm，避免地面穿透，强制仿真时间
    spawn_entity_cmd = Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=[
            '-entity', robot_name,
            '-topic', '/robot_description',
            '-z', '0.05'
        ],
        output='screen'
    )

    # 启动RViz：默认启用仿真时间
    start_rviz_cmd = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen',
        arguments=['-d', rviz_config],
        parameters=[{'use_sim_time': True}]
    )

    # 正确启动顺序：先TF → 再Gazebo → 生成机器人 → 最后RViz
    ld = LaunchDescription()
    ld.add_action(robot_state_publisher_node)
    ld.add_action(start_gazebo_cmd)
    ld.add_action(spawn_entity_cmd)
    ld.add_action(start_rviz_cmd)

    return ld