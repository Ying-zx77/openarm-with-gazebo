#!/bin/bash

# 终止所有 Gazebo 相关进程
killall -9 gazebo gzserver gzclient ros2

# 释放默认端口
sudo fuser -k 11345/tcp

# 可选：等待一段时间
sleep 1

# 启动您的项目
cd ~/catkin_ws
source install/setup.bash
ros2 launch elite_ec66_moveit_config gazebo.launch.py
