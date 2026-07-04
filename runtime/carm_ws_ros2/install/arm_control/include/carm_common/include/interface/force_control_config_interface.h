#pragma once

#include "log_manager.h"
#include "types/carm_state_define.h"

class ForceControlConfigEvent {
public:
    virtual ~ForceControlConfigEvent(){};
    virtual void onModeSwitch(const int* mode) {
        for (size_t i = 0; i < 3; i++) {
            mode_[i] = mode[i];
        }
    }
    virtual void onBasinTrapDetectionEvent(bool flag) {
        mwarn("onBasinTrapDetectionEvent not implemented");
    };
    virtual void onCartesianOffsetCheckEvent(bool flag, double thre) {
        mwarn("onCartesianOffsetCheckEvent not implemented");
    }
    virtual void onJointOffsetCheckEvent(bool flag, std::array<double, CARM_MAX_AXIS_NUM> thre) {
        mwarn("onJointOffsetCheckEvent not implemented");
    }
    virtual void onForceOverThreDetectionEvent(bool flag) {
        mwarn("onForceOverThreDetectionEvent not implemented");
    }
    virtual void onStableWpDetectionEvent(const bool& enable,
                                          const double& distance,
                                          const double& margin) {
        mwarn("onStableWpDetectionEvent not implemented");
    }
    virtual void onReloadConfigEvent() { mwarn("onReloadConfigEvent not implemented"); };
    virtual void getCurrentMode(int* mode) {
        for (size_t i = 0; i < 3; i++) {
            mode[i] = mode_[i];
        }
    }

public:
    int mode_[3] = {0};
};
