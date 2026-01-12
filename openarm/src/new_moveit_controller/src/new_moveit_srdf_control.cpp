#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <iostream>
#include <chrono>
#include <thread>

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<rclcpp::Node>("new_moveit_srdf_controller");
    
    // 创建机械臂和夹爪的 MoveGroup 接口
    moveit::planning_interface::MoveGroupInterface arm_group(node, "arm");
    moveit::planning_interface::MoveGroupInterface gripper_group(node, "gripper");
    
    // 设置运动参数
    arm_group.setMaxVelocityScalingFactor(0.35);
    arm_group.setMaxAccelerationScalingFactor(0.20001);
    gripper_group.setMaxVelocityScalingFactor(0.10001);
    gripper_group.setMaxAccelerationScalingFactor(0.10001);
    
    std::cout << "\n=== UR3 完整控制程序 ===" << std::endl;
    
    // 显示可用的预设位姿
    std::cout << "机械臂预设位姿:" << std::endl;
    for (const auto& target : arm_group.getNamedTargets()) {
        std::cout << "  - " << target << std::endl;
    }
    
    std::cout << "\n夹爪预设位姿:" << std::endl;
    for (const auto& target : gripper_group.getNamedTargets()) {
        std::cout << "  - " << target << std::endl;
    }
    
    // 执行类似 Python 版本的完整序列
    std::cout << "\n=== 开始执行控制序列 ===" << std::endl;
    
    // 1. 回到 home 位置
    std::cout << "1. 移动到 home 位置..." << std::endl;
    arm_group.setNamedTarget("home");
    if (arm_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // 2. 打开夹爪
    std::cout << "2. 打开夹爪..." << std::endl;
    gripper_group.setNamedTarget("open");
    if (gripper_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // 3. 移动到 move1 位置
    std::cout << "3. 移动到 move0 位置..." << std::endl;
    arm_group.setNamedTarget("move0");
    if (arm_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // 5. 移动到 move1 位置
    std::cout << "4. 移动到 move1 位置..." << std::endl;
    arm_group.setNamedTarget("move1");
    if (arm_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    // 4. 关闭夹爪
    std::cout << "5. 关闭夹爪..." << std::endl;
    gripper_group.setNamedTarget("close");
    if (gripper_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // 5. 移动到 move3 位置
    std::cout << "6. 移动到 move2 位置..." << std::endl;
    arm_group.setNamedTarget("move2");
    if (arm_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    std::cout << "7. 移动到 move3 位置..." << std::endl;
    arm_group.setNamedTarget("move3");
    if (arm_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));
    // 6. 打开夹爪
    std::cout << "8. 打开夹爪..." << std::endl;
    gripper_group.setNamedTarget("open");
    if (gripper_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // 7. 移动到 move2 位置
    std::cout << "8. 移动到 move2 位置..." << std::endl;
    arm_group.setNamedTarget("home");
    if (arm_group.move() == moveit::core::MoveItErrorCode::SUCCESS) {
        std::cout << "✓ 成功" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    std::cout << "\n=== 控制序列完成 ===" << std::endl;
    
    rclcpp::shutdown();
    return 0;
}
