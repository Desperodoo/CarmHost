#pragma once

#include <jsoncpp/json/json.h>

#include "kinematics_adaptor.h"
#include "log_manager.h"
#include "param_config.h"
#include "regulator_abstract.h"
#include "sequence_actuator.h"
#include "types/carm_state_define.h"
#include "types/trajectory_typedef.h"

enum class InterpolatorState {
    Calculating = -2,  //计算过程
    Error = -1,        //错误
    Standby = 0,       //空闲状态
    Ready = 1,         //准备状态，初始化完成
    Working = 2,       //插补中
    Finished = 3,      //插补完成，该状态表示最后一个插补点
};
enum class InterpolatorType {
    None = -1,
    Basic,
    Toppra,
    Timer,
    MoveDirectly,
    Ruckig,
    Bspline,
    Tracking,
    PVT,
};

class InterpolatorAbstract {
public:
    struct ExternalIO {
        enum DelayType {  //基于起点还是终点
            Start = 0,
            End
        };
        enum DelayMode {  //基于位置还是时间
            Time = 0,
            Pos
        };
        struct IOInfo {
            int rtu_index = 0;
            int card_index = 0;
            int index = 0;
            int value = 0;
        };
        DelayType type = Start;
        DelayMode mode = Time;
        double delay_value = 0;  //延时参数, ms
        IOInfo io_info;
    };

public:
    int arm_index_;
    std::shared_ptr<carm::ArmParamter> arm_param_;
    kine::CarmAbstractKinematicsPtr ptr_kinematics_;
    RobotConfigParam config_;
    double time_step_ = 0;  // cycle period

    TaskIdentifyInfo task_info_;

    InterpolatorType interpolator_type_ = InterpolatorType::None;

    InterpolatorState interpolator_state_ = InterpolatorState::Standby;
    int module_id = 0;
    int total_interpolate_counts_ = 0;
    int current_interpolate_counts_ = 0;
    double total_duration_sec_ = 0.0;
    double cur_duration_sec_ = 0.0;
    bool task_done_ = false;

    carm::RobotState current_interpolate_state_;
    carm::PosInformation current_pos_;
    Json::Value extra_response_;  //插补器特殊响应
    bool use_regulator_ = true;   //是否使用调节器，离线计算时，禁用调节器
    double regulate_factor_ = 1.0;
    double joint_vel_amp_factor_ = 1.0;

    bool ready_to_run = false;

    std::mutex io_mutex_;
    std::vector<ExternalIO> external_io_;
    std::function<void(int, int, int, int)> external_io_func_ = nullptr;

public:
    InterpolatorAbstract() {}
    virtual ~InterpolatorAbstract(){};

    void setInterpolatorType(InterpolatorType type) { interpolator_type_ = type; }
    InterpolatorType getType() { return interpolator_type_; }

    void initArmParam(int index, double control_period, std::shared_ptr<carm::ArmParamter> param) {
        arm_index_ = index;
        arm_param_ = param;
        if (arm_param_ == nullptr) {
            mwarn("arm_param_ is nullptr");
            return;
        }
        time_step_ = control_period;
        config_.resize(arm_param_->dof);
        config_.dof = arm_param_->dof;
        config_.line_vel = arm_param_->line_vel;
        config_.line_acc = arm_param_->line_acc;
        config_.line_dec = arm_param_->line_dec;
        config_.line_jerk = arm_param_->line_jerk;
        config_.ori_vel = arm_param_->ori_vel;
        config_.ori_acc = arm_param_->ori_acc;
        config_.ori_dec = arm_param_->ori_dec;
        config_.ori_jerk = arm_param_->ori_jerk;
        config_.joint_vel_amp_factor = arm_param_->joint_vel_amp_factor;
        joint_vel_amp_factor_ = arm_param_->joint_vel_amp_factor;
        for (int i = 0; i < config_.dof; ++i) {
            config_.axis_type[i] = (AxisType) arm_param_->axis_type[i];
            config_.joint_vel[i] = arm_param_->joint_vel[i];
            config_.joint_acc[i] = arm_param_->joint_acc[i];
            config_.joint_dec[i] = arm_param_->joint_dec[i];
            config_.joint_jerk[i] = arm_param_->joint_jerk[i];
            config_.axis_limit_lower[i] = arm_param_->limit_lower[i];
            config_.axis_limit_upper[i] = arm_param_->limit_upper[i];
        }
        initialize();
    }
    void setKinematicsPtr(kine::CarmAbstractKinematicsPtr ptr) { ptr_kinematics_ = ptr; }
    void registerExternalIOFunc(std::function<void(int, int, int, int)> func) {
        external_io_func_ = func;
    }
    void updateDof(int dof) { config_.dof = dof; }
    RobotConfigParam getConfig() { return config_; }
    void setConfig(const RobotConfigParam& config) { config_ = config; }
    void setTaskInfo(const TaskIdentifyInfo& task_info) { task_info_ = task_info; }
    TaskIdentifyInfo getTaskInfo() { return task_info_; }
    std::string getTaskKey() { return task_info_.task_key; }

    virtual void initialize() {}
    /**
     * @brief init trajectory, calculate path parameters, velocity plan
     *
     * @param ptr_command as input
     * @param ptr_trajectory as return
     * @return int
     */
    virtual InterpolatorState init(MotionCommand& cmd) {
        mwarn("未实现");
        return InterpolatorState::Error;
    }

    virtual InterpolatorState runOnline(carm::PosInformation& interpolatePos) = 0;

    virtual InterpolatorState getState() { return interpolator_state_; }
    virtual carm::PosInformation getCurrentPos() { return current_pos_; }

    virtual bool isFinished() {
        bool to_return = task_done_;
        // task_done_ = false;
        return to_return;
    }
    /**
     * @brief Get the total duration of the full path
     *
     * @return double
     */
    virtual double getTotalInterpolateCount() { return total_interpolate_counts_; }
    /**
     * @brief return current duration from start(ms)
     *
     * @return double
     */
    virtual double getCurrentInterpolateCount() { return current_interpolate_counts_; }
    virtual void setStartDuration(double duration) { cur_duration_sec_ = duration; }
    virtual double getTotalDuration() { return total_duration_sec_; }
    virtual double getCurrentDuration() { return cur_duration_sec_; }
    virtual double getRemainDuration() { return total_duration_sec_ - cur_duration_sec_; }
    virtual void reset() {}

    virtual bool stopRunning() { return true; }

    virtual void setExtraProperty(const Json::Value& params) {}

    virtual void recieveSignal(const Json::Value& sig_json) {}
    /**
     * @brief Get the extra response object
     *
     * @return Json::Value
     */
    Json::Value getResponse() { return extra_response_; }

    void setRegulated(bool flag) { use_regulator_ = flag; }

    void setRegulateFactor(double factor) { regulate_factor_ = factor; }

    void setExternalIO(ExternalIO io) {
        // std::unique_lock<std::mutex> lock(io_mutex_);
        external_io_.push_back(io);
    }
    void clearExternalIO() {
        // std::unique_lock<std::mutex> lock(io_mutex_);
        external_io_.clear();
    }
    void processExternalIO();
};