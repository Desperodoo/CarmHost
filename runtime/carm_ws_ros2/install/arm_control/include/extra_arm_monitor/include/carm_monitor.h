#pragma once
#include "arm_monitor_abstract.h"
#include "interface/debug_interface.h"
#include "log_time.h"
#include "motor_controller.h"
#include "motor_initialize.h"
#include "param_config.h"
#include "server.h"
#include "types/carm_state_define.h"

class MotorInitialize;
class CArmMonitor : public ExtraArmMonitorInterface, public carm::iDebugger {
public:
    CArmMonitor(int index);
    ~CArmMonitor();

    virtual void setMotorFsmMode(carm_fsm::ServoMode mode) override;
    virtual void setServoStatus(bool status) override;
    virtual bool getServoStatus() override;
    virtual bool isReady() override;
    virtual bool emergencyStop() override;
    virtual void clearError() override;
    virtual void reset() override;

    virtual void runOnline() override;
    virtual void recieveStates(const carm::RobotState& joint_state) override;

    virtual bool setZeroPosition(const int axis_id) override;

    virtual std::vector<int> checkDmMotorId() override;

    virtual bool setEndEffectorCtr(const std::vector<double>& eeff_pos,
                                   const std::vector<double>& eeff_vel,
                                   const std::vector<double>& eeff_tau,
                                   bool set_tau = true) override;

    virtual bool allowPointOut() override;

    void syncRobotState();

    virtual bool isArmHasError() override;

private:
    std::shared_ptr<carm::ArmParamter> arm_param_;

    carm::RobotState current_joint_state_;
    carm::RobotState target_joint_state_;

    carm::RobotState points_cache_;

    carm::EndEffectorData eeff_cache_;

    bool servo_state = false;

    int mode_change_cnts = 0;

    MotorInfo_t cur_motor_info_;
};