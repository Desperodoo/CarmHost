#pragma once
#include <mutex>
#include <string>

#include "sequence_actuator.h"
#include "types/carm_state_define.h"
enum class InterpolateFirstPointType {
    ControlLoopPoint = 0,
    ContinuousPathLinkPoint = 1,
    ArmActualPoint = 2,
};
static std::map<InterpolateFirstPointType, std::string> first_point_type_map{
        {InterpolateFirstPointType::ControlLoopPoint, "ControlLoopPoint"},
        {InterpolateFirstPointType::ContinuousPathLinkPoint, "ContinuousPathLinkPoint"},
        {InterpolateFirstPointType::ArmActualPoint, "ArmActualPoint"},
};
class InterpolatorStateMonitor {
private:
    int last_state_ = 0;
    int current_state_ = 0;
    InterpolateFirstPointType first_point_type_ = InterpolateFirstPointType::ControlLoopPoint;

public:
    std::string listener_name_ = "";
    int interpolator_type_ = -1;

public:
    InterpolatorStateMonitor(const std::string& id = "") : listener_name_(id) {}
    virtual ~InterpolatorStateMonitor() {}
    void stateMonitor(int state, const carm::PosInformation& cur_interpolator_pos) {
        if (state == 0 && current_state_ != 0) {
            interpolatorSwitchToStandby(cur_interpolator_pos);
        }
        last_state_ = current_state_;
        current_state_ = state;
    }
    void init(int it_type, InterpolateFirstPointType type) {
        interpolator_type_ = it_type;
        first_point_type_ = type;
    }
    int getCurrentState() { return current_state_; }
    int getLastState() { return last_state_; }
    virtual void interpolatorSwitchToStandby(const carm::PosInformation& cur_interpolator_pos) {}
    virtual void interpolatorReadyToRun(const carm::PosInformation& cur_interpolator_pos,
                                        int type) {}
};