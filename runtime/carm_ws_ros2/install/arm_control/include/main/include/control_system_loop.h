
#pragma once

#include "carm_abstract_kinematics.h"
#include "carm_initialize_interface.h"
#include "communication_server.h"
#include "control_loop.h"
#include "fsm_abstract.h"
#include "log_manager.h"
#include "log_mutex.h"
#include "power_check/adc_monitor.h"
#include "rgb_leds/rgb_leds.h"
#include "thread_driver/thread_runnable.h"
#include "types/actual_robot_state.h"
#include "types/fsm_define.h"

class InterpolatorAdaptorManager;
namespace carm {
class WebsocketServer;
class ControlLoop;
class PlanningLoop;
class ControlSystemLoop : public MainThreadRunnable, public iInitializable, public RgbLed {
public:
    ControlSystemLoop();

    virtual bool onInitialize() override;
    virtual void onStart() override;
    virtual void onDestory() override;

    virtual void mRun() override;
    // 定期上报
    std::string sendRobotState();
    void packRobotState(Json::Value& response_json);
    std::string processCommand(const std::string& str);

public:
    std::string remoteRecieveCommand(const std::string& str);

    std::string remote_heartbeat(const std::string& str);
    std::string remote_webRecieveTasks(const std::string& str);
    std::string remote_trajectoryTrackingTasks(const std::string& str);
    std::string remote_stopSignals(const std::string& str);

    // 设置
    std::string remote_setControlMode(const std::string& str);  // position 拖动  阻抗
    std::string remote_setDebugMode(const std::string& str);
    std::string remote_setServoEnable(const std::string& str);
    std::string remote_setSpeedLevel(const std::string& str);
    std::string remote_setBroadcastRate(const std::string& str);
    std::string remote_setZeroPosition(const std::string& str);
    std::string remote_setControllerErrorReset(const std::string& str);
    std::string remote_setTeleoperationMode(const std::string& str);  // 遥操作
    std::string remote_setRedundancyTau(const std::string& str);  // 主臂接收从臂发送的冗余数据

    // 工具，用户坐标系
    std::string remote_setToolData(const std::string& str);
    std::string remote_setUserData(const std::string& str);
    std::string remote_userCalibration(const std::string& str);
    std::string remote_toolCalibration(const std::string& str);
    std::string remote_setEffectorCtr(const std::string& str);
    std::string remote_getCoordinate(const std::string& str);

    // 参数处理
    std::string remote_getConfigFile(const std::string& str);
    std::string remote_setConfigFile(const std::string& str);
    std::string remote_getJointParams(const std::string& str);
    std::string remote_setJointParams(const std::string& str);
    std::string remote_setAxisKinematicsParams(const std::string& str);
    std::string remote_getAxisKinematicsParams(const std::string& str);
    std::string remote_setCartesianKinematicsParams(const std::string& str);
    std::string remote_getCartesianKinematicsParams(const std::string& str);
    std::string remote_setOrientationKinematicsParams(const std::string& str);
    std::string remote_getOrientationKinematicsParams(const std::string& str);

    // 动力学
    std::string remote_dynamicsCalibration(const std::string& str);
    std::string remote_setCollisionConfig(const std::string& str);

    // 软件工具
    std::string remote_getKinematics(const std::string& str);
    std::string remote_getErrorLogFile(const std::string& str);
    std::string remote_setTrajRecorder(const std::string& str);
    std::string remote_teachRecorder(const std::string& str);
    std::string remote_getArmIntrinsicProperties(const std::string& str);
    std::string remote_checkDmMotorId(const std::string& str);

private:
    void initServer(int mode);
    bool getProtocolHead(const Json::Value& cmd_json,
                         std::string& cmd_id,
                         std::string& task_key,
                         int& arm_index);
    void onArmError(int index, const carm::LogMessage& msg);

private:
    // 核心指针
    std::shared_ptr<ControlLoop> control_loop_;                       // 控制器循环
    std::shared_ptr<PlanningLoop> planning_loop_;                     // 规划器循环
    std::shared_ptr<carm::WebsocketServer> websocket_server_handle_;  // 消息句柄
    std::shared_ptr<carm::CommunicationServer> server_handle = nullptr;
    std::shared_ptr<InterpolatorAdaptorManager> interpolator_adaptor_manager_;  // 插补器生成器
    std::shared_ptr<ADCMonitor> adc_monitor_;                                   // 电压检测

    // 核心变量
    std::map<std::string, std::function<std::string(std::string)>>
            remote_handle_map;                                     // 接口回调函数
    std::vector<kine::CarmAbstractKinematicsPtr> ptr_kinematics_;  // 运动学指针
    DataQueue<std::string> cmd_queue_;                             // 待处理输入数据队列

    // 臂的基础信息
    std::vector<int> arm_dof_;  // 轴个数

    // 逻辑相关参数
    bool system_quit_ = false;
    bool adc_is_initialized_ = false;
    // log_time::TimerUnit adc_time_;
    bool ups_effect = false;

    // 遥操作模式
    uint force_teleoperation_mode = 0;  // 0: 关闭遥操， 1: 主臂 2: 从臂

    std::vector<carm_fsm::FsmMode> cur_fsm_mode_;
    std::vector<bool> is_task_basy_;

    //////////////////////////////////////////////////////////////////
    // 注意，以下成员变量仅sendRobotState线程可以使用（广播机器人状态），避免抢占

    // 记录轴状态，变化则反馈
    std::vector<std::vector<int>> last_axis_mode_;
    std::vector<std::vector<int>> last_axis_servo_;
    std::vector<std::vector<int>> last_axis_err_code_;

    ArmData arm_data_;  // 注意，仅sendRobotState线程可以使用（广播机器人状态），避免抢占
    unsigned long send_msg_counts = 0;  // 消息序列验证数
};
}  // namespace carm
