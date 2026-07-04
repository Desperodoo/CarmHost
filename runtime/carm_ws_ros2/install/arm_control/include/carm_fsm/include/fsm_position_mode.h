#pragma once

#include <memory>

#include "carm_abstract_kinematics.h"
#include "fsm_abstract.h"
#include "interpolator_manager.h"
#include "log_time.h"
namespace kine {
class CarmAbstractKinematics;
}
namespace carm_fsm {
class FsmPositionMode : public FsmAbstract {
public:
    FsmPositionMode(int index);
    ~FsmPositionMode(){};

    virtual bool onEnter() override;
    virtual bool run() override;
    virtual bool onExit() override;

    void registerInterpolateAdaptor(std::shared_ptr<InterpolatorAdaptor> adaptor) {
        interpolator_adaptor = adaptor;
    }

private:
    bool checkMotionSpeedLimit(carm::PosInformation& target_pos);
    bool checkMotionDifferenceLimit(const carm::PosInformation& target_pos);

private:
    double period;  // 插补周期
    log_time::TimerUnit cycle_timer;

    std::shared_ptr<kine::CarmAbstractKinematics> ptr_kinematics = nullptr;
    std::shared_ptr<InterpolatorAdaptor> interpolator_adaptor = nullptr;
};
}  // namespace carm_fsm