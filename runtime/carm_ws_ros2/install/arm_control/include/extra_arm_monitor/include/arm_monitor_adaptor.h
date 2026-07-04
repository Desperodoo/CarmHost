#pragma once

#include "arm_monitor_abstract.h"
#include "types/carm_state_define.h"
namespace carm {
class MultiControlApi;
}
class ExtraArmMonitorAdaptor {
public:
    ExtraArmMonitorAdaptor();
    ~ExtraArmMonitorAdaptor();

    static ExtraArmMonitorAdaptor& get_extra_arm_monitor() {
        static ExtraArmMonitorAdaptor arm_adaptor;
        return arm_adaptor;
    }

    void assignMonitor();

    ExtraArmMonitorInterface* getArmMonitor(int index) { return arm_monitor_[index]; }

    void setMotorFsmMode(int index, carm_fsm::ServoMode mode);
    void setServoStatus(int index, bool status);
    bool getServoStatus(int index);

    void runOnline(int index);
    void recieveStates(int index, const carm::RobotState& joint_state);

    bool isReady(int index);
    bool emergencyStop();

    bool setZeroPosition(int index, const int axis_id);

    std::vector<int> checkDmMotorId(int index);

    bool setEndEffectorCtr(int index,
                           const std::vector<double>& eeff_pos,
                           const std::vector<double>& eeff_vel,
                           const std::vector<double>& eeff_tau,
                           bool set_tau = true);

    void getErrorInfo(int index,
                      carm::CarmErrorCode& carm_error_code,
                      int& err_code,
                      std::string& err_msg);

    bool allowPointOut(int index);

    void clearError(int index);

public:
    ExtraArmMonitorInterface* operator[](int index) { return arm_monitor_[index]; }

private:
    std::vector<ExtraArmMonitorInterface*> arm_monitor_;

    bool is_connected_ = false;
};

#define arm_adaptor_global ExtraArmMonitorAdaptor::get_extra_arm_monitor()