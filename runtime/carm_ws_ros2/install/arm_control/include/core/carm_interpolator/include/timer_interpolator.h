#pragma once

#include "carm_interpolator_abstract.h"
#include "log_time.h"

class TimerInterpolator : public InterpolatorAbstract {
public:
    TimerInterpolator();
    ~TimerInterpolator();
    virtual InterpolatorState init(MotionCommand& cmd) override;

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) override;
    virtual void reset() override;
    virtual void recieveSignal(const Json::Value& sig_json) override;

private:
    carm::RobotState cur_joint_state_;

    carm::RobotState init_joint_pos_;
    bool entry_flag_ = false;

    double delay_time_ms = 0;
    log_time::TimerUnit delay_timer;

    std::map<std::string, bool> signals_status_;
    std::map<std::string, bool> monitoring_signals_;
    std::mutex sig_mutex_;

    std::vector<std::pair<int, int>> conditions_;
    int timeout_level_ = 0;  // 0-正常运行，1-警告，2-错误
    int output_io_ = -1;
    int output_io_value_ = -1;

    bool is_no_delay_ = false;
};