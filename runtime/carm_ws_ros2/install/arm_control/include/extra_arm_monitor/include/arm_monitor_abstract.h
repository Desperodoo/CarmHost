#pragma once
#include <jsoncpp/json/json.h>

#include <memory>

#include "carm_trajectory_recorder.h"
#include "types/actual_robot_state.h"
#include "types/carm_state_define.h"
#include "types/fsm_define.h"

class ExtraArmMonitorInterface {
public:
    const carm::ActualRobotState& getActualRobotState() { return actual_robot_state_; }
    virtual ~ExtraArmMonitorInterface(){};

    virtual void setMotorFsmMode(carm_fsm::ServoMode mode) { controller_fsm_mode_ = mode; }

    virtual void setServoStatus(bool status) {
        mwarn("未实现");
        return;
    }
    virtual bool getServoStatus() {
        mwarn("未实现");
        return false;
    }
    virtual bool isReady() = 0;
    virtual bool isArmHasError() = 0;
    virtual bool emergencyStop() {
        mwarn("未实现");
        return false;
    }
    virtual void reset() { clearError(); }
    virtual void recieveStates(const carm::RobotState& joint_state) = 0;
    virtual void runOnline() = 0;

    virtual bool setZeroPosition(const int axis_id) {
        mwarn("未实现");
        return false;
    }

    virtual std::vector<int> checkDmMotorId() {
        mwarn("未实现");
        return {};
    }
    virtual bool setEndEffectorCtr(const std::vector<double>& eeff_pos,
                                   const std::vector<double>& eeff_vel,
                                   const std::vector<double>& eeff_tau,
                                   bool set_tau = true) {
        mwarn("未实现");
        return false;
    }
    virtual void getErrorInfo(carm::CarmErrorCode& carm_error_code,
                              int& err_code,
                              std::string& err_msg) {
        carm_error_code = carm_error_code_;
        err_code = error_code;
        err_msg = error_msg;
    }
    virtual int setOutputIO(int module_id, int io_num, int io_value) {
        mwarn("未实现");
        return -1;
    }
    virtual int getInputIO(int module_id, std::vector<int>& io_value) {
        // mwarn("未实现");
        return -1;
    }
    virtual int getOutputIO(int module_id, std::vector<int>& io_value) {
        // mwarn("未实现");
        return -1;
    }
    virtual bool allowPointOut() { return true; };
    virtual void clearError() {
        error_code = 0;
        error_msg = "";
    }

public:
    /**
     * @brief Set the Traj Record object
     *
     * @param traj_record_flag
     * -1: 关闭轨迹记录
     * 0: 用于拖动示教，保存关节角
     * 1: 用于动力学参数辨识，保存关节角和力矩
     * 2: 用于检查动力学参数是否正确，保存计算力矩和反馈力矩
     * 3: 记录关节插补轨迹和反馈实际轨迹，用于验证轨迹跟随情况
     */
    virtual void setTrajRecord(int traj_record_flag) { traj_record_flag_ = traj_record_flag; }

public:
    int traj_record_flag_ = -1;
    int arm_index_;
    carm::ActualRobotState actual_robot_state_;

    int error_code = -10000;
    std::string error_msg = "未归类";
    carm::CarmErrorCode carm_error_code_ = carm::ERR_EXTRA_ARM_STATE;

    std::vector<int> motor_err_codes_;
    std::vector<std::string> motor_err_msgs_;

    carm_fsm::ServoMode controller_fsm_mode_;

    bool set_flag_ = false;

    bool motor_flag_ = false;
};