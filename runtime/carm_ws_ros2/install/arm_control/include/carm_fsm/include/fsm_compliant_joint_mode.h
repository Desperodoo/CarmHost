#pragma once

#include <memory>

#include "dynamics_adaptor.h"
#include "fsm_abstract.h"
namespace kine {
class CarmAbstractKinematics;
}
namespace carm_fsm {
class FsmCompliantJointMode : public FsmAbstract {
public:
    FsmCompliantJointMode(int index);
    ~FsmCompliantJointMode(){};

    virtual bool onEnter() override;
    virtual bool run() override;
    virtual bool onExit() override;

private:
    bool checkMotionSpeedLimit(const std::vector<double> joint_pos);

private:
    carm::RobotState pre_joint_state;
};
}  // namespace carm_fsm