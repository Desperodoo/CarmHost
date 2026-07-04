#pragma once

#include "dynamics_adaptor.h"
#include "fsm_abstract.h"
#include "interpolator_manager.h"
#include "tracking_interpolator.h"

namespace kine {
class CarmAbstractKinematics;
}
namespace carm_fsm {
class FsmTeleoperationMode : public FsmAbstract {
public:
    FsmTeleoperationMode(int index);
    ~FsmTeleoperationMode(){};

    virtual bool onEnter() override;
    virtual bool run() override;
    virtual bool onExit() override;

    // 主臂接收从臂冗余力矩
    void setSlaveTau(const std::vector<double>& redundancy_tau, const double& eeff_tau);

private:
    bool checkMotionSpeedLimit(const std::vector<double> joint_pos);

private:
    std::mutex tau_mutex;
    carm::RobotState pre_joint_state;
    std::vector<double> redundancy_tau_;
    double eeff_tau_;
};
}  // namespace carm_fsm