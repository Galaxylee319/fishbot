import launch
import launch_ros
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    # 获取默认路径
    pkg_path = get_package_share_directory('fishbot_description')
    default_model_path = pkg_path + '/urdf/fishbot/fishbot.urdf.xacro'

    # Launch 参数
    action_declare_arg_model_path = launch.actions.DeclareLaunchArgument(
        name='model',
        default_value=str(default_model_path),
        description='URDF绝对路径'
    )

    default_rviz_config_path = pkg_path + '/config/rviz/display_model.rviz'

    # 提取 robot_description（xacro）
    robot_description = launch_ros.descriptions.ParameterValue(
        launch.substitutions.Command(
            ['xacro ', launch.substitutions.LaunchConfiguration('model')]
        ),
        value_type=str
    )

    # 机器人状态发布节点（使用仿真时间）
    robot_state_publisher_node = launch_ros.actions.Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        parameters=[
            {'robot_description': robot_description},
            {'use_sim_time': False}
        ],
        output='screen'
    )

    # 关节状态发布节点
    joint_state_publisher_node = launch_ros.actions.Node(
        package='joint_state_publisher',
        executable='joint_state_publisher',
        parameters=[{'use_sim_time': False}],
        output='screen'
    )

    # RViz2
    rviz_node = launch_ros.actions.Node(
        package='rviz2',
        executable='rviz2',
        arguments=['-d', default_rviz_config_path],
        parameters=[{'use_sim_time': False}],
        output='screen'
    )

    return launch.LaunchDescription([
        action_declare_arg_model_path,
        robot_state_publisher_node,
        joint_state_publisher_node,
        rviz_node
    ])
