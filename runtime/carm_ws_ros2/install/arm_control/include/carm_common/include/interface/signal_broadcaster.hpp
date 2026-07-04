#pragma once
/**
 * @file signal_broadcaster.h
 * @author nixiaowei (nixiaowei@cvte.com)
 * @brief 信号广播管理，用于控制器某些状态或信号变化时的转载管理
 * 以json字符串协议string作为参数传递，监听者需自行解析，判断是否为自己需要的信号信息
 * @version 0.1
 * @date 2022-03-07
 *
 * @copyright Copyright (c) 2022
 *
 */
#include <jsoncpp/json/json.h>

#include <functional>
#include <map>
#include <vector>

#include "log_manager.h"
#include "types/carm_state_define.h"
/**
 * @brief
 *
 */
enum class CarmSignal {
    None = 0,
    StateChanged = 1,          //状态切换
    TaskNumberChanged = 2,     //当前任务数变化
    TaskFinished = 3,          //任务完成信号
    PositionSynchronized = 4,  //控制器与机械臂点位同步信号
    SpeedLevelChanged = 5,     //
    ForceThresholdCheck,
    ForceInPositionCheck,
    DelayEvent,
    PointOutInterrupt,
};
static std::map<CarmSignal, std::string> CarmSignalStr{
        {CarmSignal::None, "None"},
        {CarmSignal::StateChanged, "StateChanged"},
        {CarmSignal::TaskNumberChanged, "TaskNumberChanged"},
        {CarmSignal::TaskFinished, "TaskFinished"},
        {CarmSignal::PositionSynchronized, "PositionSynchronized"},
        {CarmSignal::SpeedLevelChanged, "SpeedLevelChanged"},
        {CarmSignal::ForceThresholdCheck, "ForceThresholdCheck"},
        {CarmSignal::ForceInPositionCheck, "ForceInPositionCheck"},
        {CarmSignal::DelayEvent, "DelayEvent"},
        {CarmSignal::PointOutInterrupt, "PointOutInterrupt"},
};
inline Json::Value packForceInPositionSignal(bool sig_flag) {
    Json::Value sig_json;
    sig_json["sig_name"] = "ForceInPositionCheck";
    sig_json["sig_enum"] = (int) CarmSignal::ForceInPositionCheck;
    sig_json["operation"] = "broadcast";
    sig_json["flag"] = sig_flag;
    return sig_json;
}
inline Json::Value packForceInPositionCheck(bool switch_op) {
    Json::Value sig_json;
    sig_json["sig_name"] = "ForceInPositionCheck";
    sig_json["sig_enum"] = (int) CarmSignal::ForceInPositionCheck;
    sig_json["operation"] = "switch";
    sig_json["flag"] = switch_op;
    return sig_json;
}
inline Json::Value packPosSyncSig(bool sync_flag,
                                  const carm::RobotState& joint_state,
                                  const std::string& add_str) {
    Json::Value sig_json;
    sig_json["sig_name"] = "PositionSynchronized";
    sig_json["sig_enum"] = (int) CarmSignal::PositionSynchronized;
    sig_json["flag"] = sync_flag;
    for (int i = 0; i < joint_state.joint_pos.size(); i++) {
        sig_json["joint"][i] = joint_state.joint_pos[i];
    }
    sig_json["add_on"] = add_str;

    return sig_json;
};
inline Json::Value packTaskFinished(const std::string& issuer_name, const std::string& add_str) {
    Json::Value sig_json;
    sig_json["sig_name"] = "TaskFinished";
    sig_json["sig_enum"] = (int) CarmSignal::TaskFinished;
    sig_json["issuer_name"] = issuer_name;
    sig_json["add_on"] = add_str;

    return sig_json;
};
inline Json::Value packTaskNumChanged(int remain_num, const std::string& add_str) {
    Json::Value sig_json;
    sig_json["sig_name"] = "TaskNumberChanged";
    sig_json["sig_enum"] = (int) CarmSignal::TaskNumberChanged;
    sig_json["remain_num"] = remain_num;
    sig_json["add_on"] = add_str;

    return sig_json;
};
inline Json::Value packStateChanged(int last_state, int cur_state, const std::string& add_str) {
    Json::Value sig_json;
    sig_json["sig_name"] = "StateChanged";
    sig_json["sig_enum"] = (int) CarmSignal::StateChanged;
    sig_json["last_state"] = last_state;
    sig_json["cur_state"] = cur_state;
    sig_json["add_on"] = add_str;

    return sig_json;
};
class SignalBroadcaster {
private:
    int listener_id = 1;
    std::map<std::string, std::function<void(const Json::Value&)>> signal_listeners_;
    std::mutex signal_mutex;

public:
    SignalBroadcaster() {}
    ~SignalBroadcaster() {
        signal_mutex.unlock();
        signal_listeners_.clear();
    }
    static SignalBroadcaster& getInstance() {
        static SignalBroadcaster s;
        return s;
    }
    std::string registerFunc(std::function<void(const Json::Value&)> func) {
        std::lock_guard<std::mutex> lock(signal_mutex);
        std::string id = "sig_listener_id_" + std::to_string(listener_id);
        listener_id++;
        signal_listeners_[id] = func;
        minfo("SignalBroadcaster register listener %s", id.c_str());
        return id;
    }
    void releaseFunc(const std::string& id) {
        std::lock_guard<std::mutex> lock(signal_mutex);
        for (auto it : signal_listeners_) {
            if (it.first == id) {
                signal_listeners_.erase(id);
                minfo("release listener %s", id.c_str());
            }
        }
    }

    void signalBroadcast(const Json::Value& sig_json) {
        std::lock_guard<std::mutex> lock(signal_mutex);
        for (auto it : signal_listeners_) {
            if (it.second) {
                it.second(sig_json);
            }
        }
    }
};
#define signal_broadcaster_global SignalBroadcaster::getInstance()