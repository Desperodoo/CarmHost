#pragma once

#include <jsoncpp/json/json.h>

#include <atomic>
#include <mutex>

#include "carm_abstract_kinematics.h"
#include "carm_initialize_interface.h"
#include "carm_utilities/data_queue.hpp"
#include "fsm_abstract.h"
#include "interface/signal_broadcaster.hpp"
#include "sequence_actuator.h"
#include "thread_driver/thread_runnable.h"
#include "types/actual_robot_state.h"

namespace carm_fsm {
class FsmAdaptor;
}
class InterpolatorAdaptorManager;
namespace carm {
struct ArmData {
    std::vector<carm_fsm::FsmMode> controller_fsm_mode;     // 控制器状态机模式
    std::vector<carm_fsm::RobotMotionState> fsm_run_state;  // 状态机运行状态，run or standby
    std::vector<carm::RobotState> joint_state;              // 实际机器状态
    std::vector<carm::RobotState> plan_state;               // 规划输出状态

    // 伺服轴信息
    std::vector<bool> servo_status;                      // 所有关节伺服是否上使能，0-1
    std::vector<std::vector<bool>> axis_servo_state;     // 各个关节伺服是否上使能，0-1
    std::vector<std::vector<int>> axis_fsm_modes;        // 单轴伺服模式
    std::vector<std::vector<int>> axis_err_code;         // 错误码
    std::vector<std::vector<std::string>> axis_err_msg;  // 报错消息
    std::vector<std::vector<double>> motor_temperature;  // 电机温度信息
    std::vector<std::vector<double>> mos_temperature;    // mos温度信息
    std::vector<std::vector<double>> motor_vbus;         // 电机Vbus电压

    // 末端执行器信息
    std::vector<EndEffectorData> end_effector_data;       // 末端执行器相关信息
    std::vector<EndEffectorData> end_effector_plan_data;  // 电动平移夹抓规划相关信息

    ArmData() = default;

    explicit ArmData(int arm_number)
            : servo_status(arm_number),
              controller_fsm_mode(arm_number),
              fsm_run_state(arm_number),
              joint_state(arm_number),
              plan_state(arm_number),
              axis_servo_state(arm_number),
              axis_fsm_modes(arm_number),
              axis_err_code(arm_number),
              axis_err_msg(arm_number),
              end_effector_data(arm_number),
              end_effector_plan_data(arm_number),
              motor_temperature(arm_number),
              mos_temperature(arm_number),
              motor_vbus(arm_number) {}

    ArmData(const ArmData& data) = default;
    ArmData(ArmData&& data) noexcept = default;

    ArmData& operator=(const ArmData& data) = default;
    ArmData& operator=(ArmData&& data) noexcept = default;

    void init(int arm_number) {
        servo_status.resize(arm_number, 1);
        controller_fsm_mode.resize(arm_number, carm_fsm::FsmMode::IDLE);
        fsm_run_state.resize(arm_number, carm_fsm::RobotMotionState::Standby);
        joint_state.resize(arm_number);
        plan_state.resize(arm_number);
        axis_servo_state.resize(arm_number);
        axis_fsm_modes.resize(arm_number);
        axis_err_code.resize(arm_number);
        axis_err_msg.resize(arm_number);
        end_effector_data.resize(arm_number);
        end_effector_plan_data.resize(arm_number);
        motor_temperature.resize(arm_number);
        mos_temperature.resize(arm_number);
        motor_vbus.resize(arm_number);
    }

    void init(int arm_index, int dof) {
        if (arm_index >= 0 && arm_index < joint_state.size()) {
            joint_state[arm_index] = carm::RobotState(dof);
            joint_state[arm_index].fill(0);
        }
        if (arm_index >= 0 && arm_index < plan_state.size()) {
            plan_state[arm_index] = carm::RobotState(dof);
            plan_state[arm_index].fill(0);
        }
        if (arm_index >= 0 && arm_index < axis_servo_state.size()) {
            axis_servo_state[arm_index].resize(dof, false);
        }
        if (arm_index >= 0 && arm_index < axis_fsm_modes.size()) {
            axis_fsm_modes[arm_index].resize(dof, 0);
        }
        if (arm_index >= 0 && arm_index < axis_err_code.size()) {
            axis_err_code[arm_index].resize(dof, 0);
        }
        if (arm_index >= 0 && arm_index < axis_err_msg.size()) {
            axis_err_msg[arm_index].resize(dof, "");
        }
    }
};
class ControlLoop : public ForegroundRunnable, public iInitializable {
public:
    ControlLoop();
    ~ControlLoop() {}

    void setInterpolatorAdaptorManager(
            std::shared_ptr<InterpolatorAdaptorManager> interpolator_adaptor_manager) {
        interpolator_adaptor_manager_ = interpolator_adaptor_manager;
    }

    virtual bool onInitialize() override;
    virtual void onStart() override;
    virtual void onDestory() override;

    virtual void fRun() override;

    bool getArmData(ArmData& data);

    bool setControlFsmMode(int index, carm_fsm::FsmMode mode);

    void getControlFsmMode(std::vector<carm_fsm::FsmMode>& mode);

    std::shared_ptr<carm_fsm::FsmAdaptor> getFsmAdaptor(int index) { return fsm_adaptor_[index]; }

    void onError(int index);

    void setServoEnable(bool enable);

private:
    void errorHandling(int index);
    void updateRobotActualState();
    bool checkJointLimit(int index);
    void monitorFsmStatus();

private:
    std::vector<ActualRobotState> actual_robot_state_;

    // fsm
    std::vector<std::shared_ptr<carm_fsm::FsmAdaptor>> fsm_adaptor_;
    std::vector<carm_fsm::FsmMode> current_fsm_mode_;
    std::vector<carm_fsm::RobotMotionState> fsm_run_state_;

    std::shared_ptr<InterpolatorAdaptorManager> interpolator_adaptor_manager_;

    std::timed_mutex data_mutex_;

    std::vector<carm::RobotState> joint_state_;  //控制器当前位置和伺服状态

    bool servo_enable_cmd_;

    std::vector<std::unique_ptr<std::atomic<bool>>> error_handling_cmd_;
};
}  // namespace carm