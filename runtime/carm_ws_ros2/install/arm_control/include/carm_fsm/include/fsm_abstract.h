#pragma once

#include "log_manager.h"
#include "param_config.h"
#include "types/carm_state_define.h"
#include "types/fsm_define.h"

namespace carm_fsm {
enum class RobotMotionState {
    Standby = 0,  // 空闲状态，只需要更新状态
    Running,      // 运行状态，需要发布状态，同时也可以更新状态
    Control,      // 控制状态，需要发布状态，但是不允许状态更新
};
class FsmAbstract {
public:
    int arm_number_;
    int arm_index_;
    std::shared_ptr<carm::ArmParamter> arm_param_;
    FsmMode fsm_mode;
    std::string mode_name;
    RobotMotionState run_state;

    carm::RobotState actual_joint_state;  // 实际机械臂状态
    carm::RobotState output_joint_state;  // 规划输出的关节状态

public:
    FsmAbstract(int index, FsmMode mode, const std::string& name)
            : fsm_mode(mode), mode_name(name) {
        arm_number_ = param_global.arm_number;
        arm_index_ = index;
        arm_param_ = param_global[index];

        output_joint_state.joint_pos.resize(arm_param_->dof);
        output_joint_state.joint_vel.resize(arm_param_->dof);
        output_joint_state.joint_acc.resize(arm_param_->dof);
        output_joint_state.joint_tau.resize(arm_param_->dof);

        actual_joint_state.joint_pos.resize(arm_param_->dof);
        actual_joint_state.joint_vel.resize(arm_param_->dof);
        actual_joint_state.joint_acc.resize(arm_param_->dof);
        actual_joint_state.joint_tau.resize(arm_param_->dof);
    }
    virtual ~FsmAbstract() {}

    std::string getName() { return mode_name; }
    FsmMode getMode() { return fsm_mode; }

    void syncRobotState(const carm::RobotState& robot_state) { output_joint_state = robot_state; }
    virtual void updateActualRobotState(const carm::RobotState& robot_state) {
        actual_joint_state = robot_state;
    }
    carm::RobotState getOutputRobotState() { return output_joint_state; }
    RobotMotionState getRunState() { return run_state; }

public:
    virtual bool onEnter() = 0;
    virtual bool run() = 0;
    virtual bool onExit() = 0;
};
}  // namespace carm_fsm