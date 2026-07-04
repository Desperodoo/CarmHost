#pragma once

#include "fsm_abstract.h"
#include "log_manager.h"
namespace carm_fsm {
class FsmIdelMode : public FsmAbstract {
public:
    FsmIdelMode(int index) : FsmAbstract(index, FsmMode::IDLE, "IDLE") {}
    ~FsmIdelMode(){};

    virtual bool onEnter() override {
        output_joint_state = actual_joint_state;
        run_state = RobotMotionState::Standby;
        minfo("Enter controller fsm mode ----- %c%s", "green", mode_name.c_str());
        return true;
    }
    virtual bool run() override {
        run_state = RobotMotionState::Standby;
        return true;
    }
    virtual bool onExit() override {
        run_state = RobotMotionState::Standby;
        minfo("Exit fsm mode ----- %c%s", "green", mode_name.c_str());
        return true;
    }
};
}  // namespace carm_fsm