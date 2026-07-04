#pragma once
#include "regulator_abstract.h"

namespace carm {
enum StopID {
    SIG_NONE = 0,
    SIG_ARM_DISABLE,
    SIG_EMERGENCY_STOP,
    SIG_TASK_STOP,
    SIG_ARM_STOP,
    SIG_ARM_PAUSE,
    SIG_ARM_RECOVER,
};

extern std::map<StopID, std::string> stop_id_str;
extern std::map<std::string, StopID> str_to_stop_id;

class ExternalStopRegulator : public RegulatorAbstract {
public:
    ExternalStopRegulator();
    ~ExternalStopRegulator(){};

    StopID last_mode_ = StopID::SIG_NONE;

    void stop_down(StopID sig, int stop_step);
    void start_up(int start_step);
    StopID getStopStatue() { return last_mode_; }
};
}  // namespace carm