#pragma once

#include "carm_state_define.h"

namespace carm {

struct ActualRobotState {
    bool servo_fsm_status{false};  // 有关节处于错误状态 FSM
    bool servo_status{false};      // 是否所有关节上使能，上使能true or 下使能
    RobotState robot_state;
    std::vector<bool> axis_servo_state;  // 各个关节伺服上使能状态，上使能true or 下使能
    std::vector<int> axis_error_code;
    std::vector<std::string> axis_error_msg;

    std::vector<double> motor_temperature;
    std::vector<double> mos_temperature;
    std::vector<double> motor_vbus;

    // - FSM_MODE_M_ERROR = -1,   //错误，异常
    // - FSM_MODE_M_IDLE = 0,     //空闲状态
    // - FSM_MODE_M_POSITION = 1, //点位控制模式
    // - FSM_MODE_M_CURRENT = 2,  //电流控制
    // - FSM_MODE_M_HOME = 3,     //回零
    // - FSM_MODE_M_VELOCITY = 4, //速度控制
    std::vector<int> axis_fsm_modes;

    EndEffectorData end_effector_data;  // 电动平移夹抓相关信息

    // 默认构造函数
    ActualRobotState() = default;

    // 构造函数重载，提供 arm_number 参数
    explicit ActualRobotState(int arm_number) : servo_fsm_status(false), servo_status(false) {
        // 此处可以初始化其他成员变量，基于 arm_number
    }

    // 拷贝构造函数
    ActualRobotState(const ActualRobotState& state) = default;

    // 移动构造函数
    ActualRobotState(ActualRobotState&& state) noexcept = default;

    // 拷贝赋值操作符
    ActualRobotState& operator=(const ActualRobotState& state) = default;

    // 移动赋值操作符
    ActualRobotState& operator=(ActualRobotState&& state) noexcept = default;

    // 析构函数
    ~ActualRobotState() = default;
};
}  // namespace carm