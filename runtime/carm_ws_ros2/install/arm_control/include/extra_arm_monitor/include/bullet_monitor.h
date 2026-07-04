#pragma once
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <iostream>
#include <string>

#include "arm_monitor_abstract.h"
#include "interface/debug_interface.h"
#include "log_time.h"
#include "param_config.h"
#include "types/carm_state_define.h"

class BulletMonitor : public ExtraArmMonitorInterface, public carm::iDebugger {
public:
    BulletMonitor(int index);
    ~BulletMonitor();

    bool connectArm(bool cmd);
    virtual void setServoStatus(bool status) override;
    virtual void setMotorFsmMode(carm_fsm::ServoMode mode) override;
    virtual bool isReady() override;
    virtual void clearError() override;

    virtual void runOnline() override;
    virtual void recieveStates(const carm::RobotState& joint_state) override;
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
    carm::RobotState bullet_joint_state_;
    carm::EndEffectorData current_eeff_;
    carm::EndEffectorData target_eeff_;
    carm::EndEffectorData bullet_eeff_;

    bool is_connected_ = false;

    int clientSocket_ = -1;

    // 服务器的IP地址和端口号
    std::string serverIP = "127.0.0.1";
    int serverPort = 8094;
    sockaddr_in serverAddress_;
};