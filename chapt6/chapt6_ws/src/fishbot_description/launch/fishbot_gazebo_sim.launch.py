import launch
import launch_ros
from ament_index_python.packages import get_package_share_directory
from launch.launch_description_sources import PythonLaunchDescriptionSource


def generate_launch_description():
    # 获取默认路径
    robot_name_in_model = "fishbot"
    pkg_path = get_package_share_directory('fishbot_description')
    default_model_path = pkg_path + '/urdf/fishbot/fishbot.urdf.xacro'
    default_world_path = pkg_path + '/world/custom_room.world'

    # 声明 URDF 模型路径参数
    action_declare_arg_model_path = launch.actions.DeclareLaunchArgument(
        name='model',
        default_value=str(default_model_path),
        description="URDF绝对路径"
    )

    # 生成 robot_description（xacro 解析）
    robot_description = launch_ros.descriptions.ParameterValue(
        launch.substitutions.Command(
            ['xacro ', launch.substitutions.LaunchConfiguration('model')]
        ),
        value_type=str
    )

    # 注意：use_sim_time = True，等待 /clock
    # 机器人状态发布节点（使用仿真时间）
    robot_state_publisher_node = launch_ros.actions.Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        parameters=[
            {'robot_description': robot_description},
            {'use_sim_time': True}
        ],
        output='screen'
    )

    # joint_state_publisher（使用仿真时间）
    joint_state_publisher_node = launch_ros.actions.Node(
        package='joint_state_publisher',
        executable='joint_state_publisher',
        parameters=[{'use_sim_time': True}],
        output='screen'
    )

    # Gazebo 主程序（先启动 Gazebo，会发布 /clock）
    launch_gazebo = launch.actions.IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            get_package_share_directory('gazebo_ros'),
            '/launch',
            '/gazebo.launch.py'
        ]),
        launch_arguments=[
            ('world', default_world_path),
            ('verbose', 'true')
        ]
    )

    # 通过 Spawn Entity 加载 URDF 到 Gazebo（等待 robot_description topic）
    spawn_entity_node = launch_ros.actions.Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=[
            '-topic', 'robot_description',
            '-entity', robot_name_in_model,
        ],
        output='screen'
    )

    return launch.LaunchDescription([
        action_declare_arg_model_path,
        # 先启动 gazebo（会发布 /clock），然后启动发布 TF 的节点也行；
        # 放在一起也可以，因为 nodes 会在收到 /clock 后切换到仿真时间。
        launch_gazebo,
        robot_state_publisher_node,
        joint_state_publisher_node,
        spawn_entity_node
    ])
