#pragma once
#include <jsoncpp/json/json.h>

#include "carm_interpolator_abstract.h"
#include "interpolator_monitor.h"
#include "regulator_abstract.h"
#include "sequence_actuator.h"

struct InterpolatorRuntimeInfo {
    std::string interpolator_name;
    InterpolatorAbstract* interpolator_ptr;
    std::string task_key;
    bool is_active = false;

    void reset() { is_active = false; }
    ~InterpolatorRuntimeInfo() {
        if (interpolator_ptr) {
            delete interpolator_ptr;
        }
    }
};

class InterpolatorAdaptor : public iTaskBroadcast {
public:
    InterpolatorAdaptor();
    ~InterpolatorAdaptor() {}
    // 初始化函数
    void initArmParam(int index, double control_period, std::shared_ptr<carm::ArmParamter> param);
    void setKinematicsPtr(kine::CarmAbstractKinematicsPtr ptr_kinematics) {
        ptr_kinematics_ = ptr_kinematics;
    }
    // 回调注册
    // 完成任务反馈给顺序执行器的回调
    void registerTaskFinishedCallback(std::string key,
                                      std::function<void(const std::string&)> func) {
        task_finished_callback_[key] = func;
    }
    void releaseTaskFinishedCallback(std::string key) { task_finished_callback_.erase(key); }
    void registerSetDOCallback(std::function<void(int, int, int, int)> func) {
        set_do_state_ = func;
    }

    // 顺序插补函数（主运行函数）
    InterpolatorState runOnline(carm::PosInformation& interpolatePos);
    // 重置
    virtual void reset() override;
    virtual void stop() override;
    bool stop_check();
    // 分析任务函数：任务->插补器初始化（主分析函数）
    virtual void taskBroadcast(const TaskIdentifyInfo& task_info) override;
    // 不知道是什么消息回调
    void recieveSignal(const Json::Value& sig_json);
    //设置当前插补器
    void setExecutionInterpolator(std::shared_ptr<InterpolatorAbstract> exe) {
        std::unique_lock<std::mutex> lock(execution_mutex_);
        execution_interpolator_ = exe;
    }
    void getExecutionInterpolator(std::shared_ptr<InterpolatorAbstract>& exe) {
        std::unique_lock<std::mutex> lock(execution_mutex_);
        exe = execution_interpolator_;
    }
    // 获取插补器
    std::shared_ptr<InterpolatorAbstract> initInterpolator(InterpolatorType type);

public:
    InterpolatorState getInterpolatorState();
    // 速度调节因子和当前位姿设置
    void setRegulateFactor(double factor);
    void setCurrentJointState(const carm::RobotState& joint_state);

    bool getCurrentJointState(carm::RobotState& joint_state) {
        if (cur_joint_state_set_) {
            joint_state.joint_pos = cur_joint_state_.joint_pos;
            joint_state.joint_vel = cur_joint_state_.joint_vel;
            joint_state.joint_acc = cur_joint_state_.joint_acc;
        }
        return cur_joint_state_set_;
    }

private:
    // 基础指令分析解析函数，taskBroadcast调用
    bool parseMoveTCmd(const Json::Value& cmd_json, WaypointsInformation& traj_info);
    bool parseMoveDCmd(const Json::Value& cmd_json, MotionCommand& cmd);
    bool parseMoveLineArc(const Json::Value& cmd_json, MotionCommand& cmd);
    bool parseMoveJoint(const Json::Value& cmd_json, MotionCommand& cmd);
    bool parseMovePVT(const Json::Value& cmd_json, MotionCommand& cmd);
    bool jogToMove(Json::Value& cmd_json);
    void setExternalIO(InterpolatorAbstract* interpolator);

private:
    int arm_index_ = -1;
    std::shared_ptr<carm::ArmParamter> arm_param_;
    std::string str_id = "InterpolatorAdaptor";

    double time_step_ = 0.0;
    carm::RobotState cur_joint_state_;
    bool cur_joint_state_set_ = false;
    std::string signal_info_cache_ = "";
    double regulate_factor_ = 1.0;

    kine::CarmAbstractKinematicsPtr ptr_kinematics_;

    // InterpolatorAbstract* current_interpolator_ = nullptr;

    std::shared_ptr<InterpolatorAbstract> execution_interpolator_;
    std::mutex execution_mutex_;

    std::mutex state_lock_;

    std::map<std::string, std::function<void(const std::string&)>> task_finished_callback_;

    std::function<void(int, int, int, int)> set_do_state_;

    bool stop_locking_ = false;
    bool stop_need_clear_ = false;
};

class InterpolatorAdaptorManager {
private:
    std::vector<std::shared_ptr<InterpolatorAdaptor>> interpolator_adaptor_list_;

public:
    InterpolatorAdaptorManager() {}
    ~InterpolatorAdaptorManager() {}

    void assignAdaptor(int number) {
        interpolator_adaptor_list_.resize(number);
        minfo("assign interpolator adaptor %d", interpolator_adaptor_list_.size());
        for (int i = 0; i < number; i++) {
            interpolator_adaptor_list_[i] = std::make_shared<InterpolatorAdaptor>();
        }
    }
    std::shared_ptr<InterpolatorAdaptor> getAdaptor(int index) {
        // minfo("get interpolator adaptor %d, size %d", index, interpolator_adaptor_list_.size());
        return interpolator_adaptor_list_[index];
    }
    std::shared_ptr<InterpolatorAdaptor> operator[](int index) {
        return interpolator_adaptor_list_[index];
    }
    void setRobotState(int index, const carm::RobotState& joint_state) {
        interpolator_adaptor_list_[index]->setCurrentJointState(joint_state);
    }
    void reset(int index) { interpolator_adaptor_list_[index]->reset(); }
    void reset() {
        minfo("reset all interpolator");
        for (auto& adaptor : interpolator_adaptor_list_) {
            adaptor->reset();
        }
    }
};