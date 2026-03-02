# Fishbot Description 项目 Bug 修复计划

## 项目概述
这是一个 ROS2 + Gazebo 仿真的差速驱动机器人 (fishbot) 项目，包含 URDF 模型描述、Gazebo 插件配置和多个 launch 文件。

---

## 发现的 Bug 清单

### Bug 1: RViz 配置文件缺失（严重 🔴）
- **文件**: `src/fishbot_description/config/rviz/` 目录
- **问题**: 源码中 `config/rviz/` 目录为空，但有3个 launch 文件引用了该目录下的 rviz 配置文件
- **影响**: 启动任何 launch 文件时 RViz 都无法正确加载配置，可能导致 RViz 启动失败或显示为空白
- **修复**: 
  - 将 `install/` 目录中已有的 `fishbot.rviz` 复制到 `src/fishbot_description/config/rviz/` 目录
  - 为 `display_model` 模式创建简化版 rviz 配置文件（不含 LaserScan/Odometry 等仿真专用显示）
  - 为 `urdf_gazebo` 模式创建 Gazebo 仿真版 rviz 配置文件

### Bug 2: gazebo_sim.launch.py 引用不存在的 rviz 配置文件（严重 🔴）
- **文件**: [`gazebo_sim.launch.py`](src/fishbot_description/launch/gazebo_sim.launch.py:16)
- **问题**: 第16行 `rviz_config = os.path.join(pkg_share, 'config/rviz/urdf_gazebo.rviz')` 引用了不存在的文件 `urdf_gazebo.rviz`
- **影响**: RViz 启动时找不到配置文件，无法正常显示机器人
- **修复**: 创建对应的 `urdf_gazebo.rviz` 配置文件，或修改路径指向已有配置

### Bug 3: display launch 文件引用不存在的 rviz 配置文件（严重 🔴）
- **文件**: [`display_fishbot.launch.py`](src/fishbot_description/launch/display_fishbot.launch.py:17) 和 [`display_robot.launch.py`](src/fishbot_description/launch/display_robot.launch.py:14)
- **问题**: 两个文件都引用 `config/rviz/display_model.rviz`，但该文件不存在
- **影响**: 纯 RViz 可视化模式无法正常工作
- **修复**: 创建 `display_model.rviz` 配置文件

### Bug 4: gazebo_sim.launch.py 使用无效环境变量（中等 🟡）
- **文件**: [`gazebo_sim.launch.py`](src/fishbot_description/launch/gazebo_sim.launch.py:41)
- **问题**: 第41行 `additional_env={'GZ_SIM_DISABLE_SIGNAL_HANDLING': '1'}` — `GZ_SIM_*` 是 Ignition/Gz Sim 的环境变量前缀，不适用于 Gazebo Classic（本项目使用的是 Gazebo Classic，因为用了 `gazebo` 命令和 `libgazebo_ros_*.so` 插件）
- **影响**: 环境变量被忽略，不会产生错误但也没有效果
- **修复**: 移除无效的 `additional_env` 参数

### Bug 5: display_fishbot.launch.py 错误设置 use_sim_time（低 🟢）
- **文件**: [`display_fishbot.launch.py`](src/fishbot_description/launch/display_fishbot.launch.py:33)
- **问题**: 在纯 RViz 可视化模式下，`robot_state_publisher`、`joint_state_publisher` 和 `rviz2` 都设置了 `use_sim_time: True`。但这个 launch 文件不启动 Gazebo，没有 `/clock` 话题发布，设置仿真时间会导致 TF 超时
- **影响**: 机器人模型在 RViz 中可能显示为白色/闪烁，TF 树显示超时警告
- **修复**: 将 `use_sim_time` 改为 `False`，或在 launch 中增加参数让用户选择

### Bug 6: caster.urdf.xacro 中 fixed joint 包含无意义的 axis 标签（低 🟢）
- **文件**: [`caster.urdf.xacro`](src/fishbot_description/urdf/fishbot/actuator/caster.urdf.xacro:40)
- **问题**: 第40行 `<axis xyz="0 0 0" />` — fixed 类型的 joint 不需要 axis 标签，且 `0 0 0` 是无效的轴向量
- **影响**: 不会导致崩溃，但产生 URDF 解析警告
- **修复**: 移除 `<axis xyz="0 0 0" />` 标签

### Bug 7: imu.urdf.xacro 中材质名称拼写错误（低 🟢）
- **文件**: [`imu.urdf.xacro`](src/fishbot_description/urdf/fishbot/sensor/imu.urdf.xacro:14)
- **问题**: 第14行 `<material name="balck">` 应为 `black`
- **影响**: 纯视觉问题，拼写错误的材质名不影响功能
- **修复**: 将 `balck` 改为 `black`

### Bug 8: 激光传感器扫描角度范围不标准（低 🟢）
- **文件**: [`gazebo_sensor_plugin.xacro`](src/fishbot_description/urdf/fishbot/plugins/gazebo_sensor_plugin.xacro:26)
- **问题**: `min_angle` 为 0，`max_angle` 为 6.28。标准做法是使用 `-pi` 到 `pi`（即 `-3.14159` 到 `3.14159`），这样激光扫描数据的角度0对应机器人正前方
- **影响**: 激光数据的角度参考方向与 ROS 导航栈的默认预期不一致，可能影响 SLAM 和导航
- **修复**: 将 `min_angle` 改为 `-3.14159`，`max_angle` 改为 `3.14159`

---

## 修复优先级

```
严重 🔴 → 先修复（Bug 1, 2, 3）：缺少 rviz 配置文件导致 launch 无法正常工作
中等 🟡 → 其次（Bug 4）：无效环境变量
低等 🟢 → 最后（Bug 5, 6, 7, 8）：功能性小问题
```

## 涉及修改的文件

| 文件 | 操作 |
|------|------|
| `src/fishbot_description/config/rviz/display_model.rviz` | **新建** |
| `src/fishbot_description/config/rviz/urdf_gazebo.rviz` | **新建** |
| `src/fishbot_description/launch/gazebo_sim.launch.py` | **修改** - 移除无效环境变量 |
| `src/fishbot_description/launch/display_fishbot.launch.py` | **修改** - use_sim_time 改为 False |
| `src/fishbot_description/urdf/fishbot/actuator/caster.urdf.xacro` | **修改** - 移除无效 axis 标签 |
| `src/fishbot_description/urdf/fishbot/sensor/imu.urdf.xacro` | **修改** - 修正拼写错误 |
| `src/fishbot_description/urdf/fishbot/plugins/gazebo_sensor_plugin.xacro` | **修改** - 修正激光角度范围 |
