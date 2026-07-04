#pragma once

#include "dynamics_adaptor.h"
#include "interface/itool_user_interface.h"
#include "log_manager.h"
#include "param_config.h"
#include "types/carm_state_define.h"
#include "utilities/filter.h"

enum class DragControllerState {
    Error = -1,   //错误
    Standby = 0,  //空闲
    Ready,        //准备，计算完成
    Working,      //工作
    Finished,     //完成
};

class JointDragController : public iToolEvent {
private:
    std::shared_ptr<dynamics::AbstractDynamics> ptr_dynamics_ = nullptr;

    Eigen::VectorXd jnt_pos_;
    Eigen::VectorXd jnt_vel_;
    Eigen::VectorXd jnt_acc_;
    Eigen::VectorXd jnt_torq_;

    Eigen::VectorXd jnt_pos_last_;
    Eigen::VectorXd jnt_pos_carm_;

    carm::LowPassFilter lpf_pos_;
    carm::LowPassFilter lpf_vel_;
    carm::LowPassFilter lpf_vel_check_;

    DragControllerState drag_controller_state_;
    bool init_ = true;

    int init_phase_cnt_ = 0;
    int arm_index_;
    int arm_dof_;
    int tool_idx_ = 0;

public:
    JointDragController(int arm_index) {
        minfo("JointDragController construct...");
        arm_index_ = arm_index;
        arm_dof_ = param_global[arm_index]->dof;

        lpf_pos_ = carm::LowPassFilter(arm_dof_, 10, param_global.control_period);
        lpf_vel_ = carm::LowPassFilter(arm_dof_, 5, param_global.control_period);
        lpf_vel_check_ = carm::LowPassFilter(arm_dof_, 10, param_global.control_period);

        jnt_pos_.resize(arm_dof_, 1);
        jnt_vel_.resize(arm_dof_, 1);
        jnt_acc_.resize(arm_dof_, 1);
        jnt_torq_.resize(arm_dof_, 1);
        jnt_pos_last_.resize(arm_dof_, 1);

        ptr_dynamics_ = dynamics_adaptor_global[arm_index];

        tool_manager_global.attachToolEventListener(this);
        minfo("JointDragController construct finish");
    };
    ~JointDragController(){};

    void reset() {
        lpf_pos_.reset();
        lpf_vel_.reset();
        lpf_vel_check_.reset();

        init_ = true;
        init_phase_cnt_ = 0;

        drag_controller_state_ = DragControllerState::Standby;
    }

    void setActRobotState(const carm::RobotState& joint_state);

    void getJointDragTau(std::vector<double>& target_tau);

    void getJointDragTauKDL(std::vector<double>& target_tau);

    bool velocityCheck(std::vector<double> vel);

    virtual void onToolChanged(int index, int tool_index);
};

class DragControllerManager {
private:
    DragControllerManager() {}
    ~DragControllerManager() {}

public:
    static DragControllerManager& getInstance() {
        static DragControllerManager r;
        return r;
    }
    void assignDragController(const int arm_number) {
        drag_controller_list_.resize(arm_number);
        for (int i = 0; i < arm_number; i++) {
            drag_controller_list_[i] = std::make_shared<JointDragController>(i);
        }
    }
    std::shared_ptr<JointDragController> getCollisionDetector(int index) {
        if (index < drag_controller_list_.size()) {
            return drag_controller_list_[index];
        }
        return nullptr;
    }
    std::shared_ptr<JointDragController> operator[](int index) {
        return getCollisionDetector(index);
    }

    void setActRobotState(int index, const carm::RobotState& joint_state) {
        if (index < drag_controller_list_.size()) {
            drag_controller_list_[index]->setActRobotState(joint_state);
        }
    }

private:
    std::vector<std::shared_ptr<JointDragController>> drag_controller_list_;
};

#define drag_controller_manager_global DragControllerManager::getInstance()
