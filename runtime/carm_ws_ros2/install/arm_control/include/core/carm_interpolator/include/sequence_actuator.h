#pragma once

#include <jsoncpp/json/json.h>

#include "atomic"
#include "carm_utilities/data_queue.hpp"
#include "carm_utilities/enum_string.hpp"
#include "log_manager.h"
#include "types/trajectory_typedef.h"
#define TASK_MOV_GROUP 1
#define TASK_IO_GROUP 50
#define TASK_EXTRA_DEVICE_GROUP 100

// define task group start index
enum TaskID {
    TASK_NONE = 0,

    TASK_MOVJ_JOG = TASK_MOV_GROUP,  //手动单轴运动
    TASK_MOVL_JOG,                   //手动笛卡尔单方向运动
    TASK_MOVJ,
    TASK_MOVL,
    TASK_MOVC,
    TASK_MOVT,  // 连续路径点，需要TOPP进一步插补
    TASK_MOVD,  // move directlyX__
    TASK_PVT,
    TASK_TRACKING,

    TASK_SIGNAL = TASK_IO_GROUP,  // 留下可能IO执行需要，但是当前插补器不支持
    TASK_TIMER,                   // doing delay job
    TASK_FORCE_OPERATION,
};

enum class TaskLevel {
    Task_General = 0,   //普通权限，顺序执行
    Task_Override = 1,  //最高权限，使当前任务立即完成，并执行该任务
};
enum class TaskExecuteStatus { Task_Wait_Execute = 0, Task_Executing, Task_Executed };
extern std::map<TaskID, std::string> task_id_str;
extern std::map<std::string, TaskID> str_to_task_id;
extern std::map<TaskLevel, std::string> task_level_str;
extern std::map<std::string, TaskLevel> str_to_task_level;
struct TaskBriefInfo {
    TaskID task_id;
    std::string task_key = "";
    TaskLevel task_level;
};
struct TaskIdentifyInfo {
    TaskID task_id;
    std::string task_key;
    TaskLevel task_level = TaskLevel::Task_General;
    Json::Value task_json = Json::nullValue;

    TaskIdentifyInfo() = default;

    TaskIdentifyInfo(const TaskIdentifyInfo& other) = default;
    TaskIdentifyInfo(TaskIdentifyInfo&& other) noexcept = default;

    TaskIdentifyInfo& operator=(const TaskIdentifyInfo& other) = default;
    TaskIdentifyInfo& operator=(TaskIdentifyInfo&& other) noexcept = default;

    void reset() {
        task_id = TASK_NONE;
        task_key.clear();
        task_level = TaskLevel::Task_General;
        task_json = Json::nullValue;
    }

    bool operator==(const TaskIdentifyInfo& other) const {
        return task_id == other.task_id && task_level == other.task_level &&
               task_key == other.task_key;
    }

    bool operator!=(const TaskIdentifyInfo& other) const { return !(*this == other); }

    void print() const {
        minfo("[task_id]       --%s", task_id_str[task_id].c_str());
        minfo("[task_key]      --%s", task_key.c_str());
        minfo("[task_level]    --%s", task_level_str[task_level].c_str());
    }
};

enum ActuatorErrorCode { ACTUATOR_EXE_SUCCESS = 0, ACTUATOR_EXE_FAILD, ACTUATOR_TASK_DONE_ERR };

class iTaskStatusListener {
public:
    virtual ~iTaskStatusListener() {}
    virtual void onTaskFinished(int index,
                                const TaskIdentifyInfo& task_info,
                                const std::string& issuer_name) = 0;
};
// 任务管理器管理接口
class iTaskBroadcast {
public:
    virtual ~iTaskBroadcast() {}
    /**
     * @brief a string sig msg, you can prase it with jsoncpp
     *        usually use to interrupte interpolator working, and go to a new
     * target point msg should carry a extra points infomation
     *
     * @param task_info
     */
    // 输入执行任务
    virtual void taskBroadcast(const TaskIdentifyInfo& task_info) = 0;
    // 强制重置模组
    virtual void reset() = 0;
    // 停止模组，让模组按照自己的方式停止并自行复位
    virtual void stop() = 0;
    void setName(const std::string& name) { obj_name = name; }
    std::string getName() { return obj_name; }

private:
    std::string obj_name = "undefined";
};

// class SequenceActuator;
// static std::unique_ptr<SequenceActuator> actuator_instance_;

class SequenceActuator {
public:
    SequenceActuator(int index);

    void attachTaskBroadcastListener(iTaskBroadcast* task_obj);
    void attachTaskListener(iTaskStatusListener* task_obj);
    // 轮训task，接收完成回调后继续放任务
    void broadcastTask();
    // 外部添加任务
    ActuatorErrorCode setBriefInfo(const TaskIdentifyInfo& task_info);
    // 完成回调
    void onTaskFinished(const std::string& task_key);
    // 重置当前运行flag
    bool refresh_execute();
    // 返回历史参数
    TaskBriefInfo taskFeedBack();
    TaskBriefInfo taskExecute();
    // 清空任务
    bool IsBusy();
    void reset();
    void reset_task();
    void stop_task();
    // 标记当前任务
    ActuatorErrorCode setExecuteTask(const TaskIdentifyInfo& task_info);

private:
    int index_;
    std::atomic<bool> task_finished_flag_{false};
    // 对下层执行器的执行管理
    std::vector<iTaskBroadcast*> task_listener_;
    // 对下层执行器提供上报的接口
    std::vector<iTaskStatusListener*> task_finished_listener_;

    // 任务列表和对应的锁
    std::deque<TaskIdentifyInfo> task_lists_;
    std::mutex task_mutex_;
    // 当前任务标记和对应的锁
    TaskBriefInfo execute_task_;
    TaskBriefInfo task_history_;
    std::mutex execute_mutex_;
};

//

class SequenceActuatorAdaptor {
private:
    std::vector<std::shared_ptr<SequenceActuator>> actuator_list_;

public:
    static SequenceActuatorAdaptor& getActuatorInstance() {
        static SequenceActuatorAdaptor instance;
        return instance;
    }

public:
    void assignSubActuator(int number) {
        actuator_list_.resize(number);
        for (int i = 0; i < number; i++) {
            actuator_list_[i] = std::make_shared<SequenceActuator>(i);
        }
    }
    void attachTaskListener(iTaskStatusListener* task_obj) {
        for (auto& actuator : actuator_list_) {
            actuator->attachTaskListener(task_obj);
        }
    }
    ActuatorErrorCode setBriefInfo(int index, const TaskIdentifyInfo& task_info) {
        if (index >= actuator_list_.size()) {
            mwarn("index %d out of range, total size %d", index, actuator_list_.size());
            return ActuatorErrorCode::ACTUATOR_EXE_FAILD;
        }
        return actuator_list_[index]->setBriefInfo(task_info);
    }

    bool IsBusy(int index) {
        if (index >= actuator_list_.size()) {
            mwarn("index %d out of range, total size %d", index, actuator_list_.size());
            return false;
        }
        return actuator_list_[index]->IsBusy();
    }
    bool IsBusy() {
        bool busy = false;
        for (auto& actuator : actuator_list_) {
            busy |= actuator->IsBusy();
        }
        return busy;
    }

    void reset_task(int index) {
        if (index >= actuator_list_.size()) {
            mwarn("index %d out of range, total size %d", index, actuator_list_.size());
            return;
        }
        actuator_list_[index]->reset_task();
    }
    void reset_task() {
        minfo("reset all task");
        for (auto& actuator : actuator_list_) {
            actuator->reset_task();
        }
    }

    void stop_task(int index) {
        if (index >= actuator_list_.size()) {
            mwarn("index %d out of range, total size %d", index, actuator_list_.size());
            return;
        }
        actuator_list_[index]->stop_task();
    }
    void stop_task() {
        minfo("reset all task");
        for (auto& actuator : actuator_list_) {
            actuator->stop_task();
        }
    }

    void reset(int index) {
        if (index >= actuator_list_.size()) {
            mwarn("index %d out of range, total size %d", index, actuator_list_.size());
            return;
        }
        actuator_list_[index]->reset();
    }
    void reset() {
        minfo("reset all actuator");
        for (auto& actuator : actuator_list_) {
            actuator->reset();
        }
    }

public:
    std::shared_ptr<SequenceActuator> getActuator(int index) {
        if (index >= actuator_list_.size()) {
            mwarn("index %d out of range, total size %d", index, actuator_list_.size());
            return nullptr;
        }
        return actuator_list_[index];
    }
    std::shared_ptr<SequenceActuator> operator[](int index) { return getActuator(index); }

private:
    SequenceActuatorAdaptor() {}
    ~SequenceActuatorAdaptor() {}
};

#define actuator_global SequenceActuatorAdaptor::getActuatorInstance()