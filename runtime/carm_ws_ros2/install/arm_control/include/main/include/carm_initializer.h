#pragma once

// #include "interface/carm_initialize_interface.h"
#include <vector>

#include "log_time.h"
#include "rgb_leds/rgb_leds.h"

class iInitializable;

/**
 * @brief 系统启动的调度主类，全局唯一
 */
class CarmInitializer : public RgbLed {
private:
    std::vector<iInitializable*> obj_list;
    log_time::TimeUnit system_start_time;
    log_time::TimeUnit system_end_time;

public:
    CarmInitializer();
    ~CarmInitializer();

    /**
     * @brief attach 挂载启动模块
     * @param m 模块
     */
    void attach(iInitializable* m);

    /**
     * @brief Say Goodbye to an attached module
     * @param m
     */
    void bye(iInitializable* m);

    /**
     * @brief getStartTime 获取系统启动时间
     * @return 系统启动时间
     */
    log_time::TimeUnit getStartTime();

    /**
     * @brief init 对应 onInitialize 的初始化函数
     */
    int init(int argc = 0, char* argv[] = NULL);

    /**
     * @brief start 对应 onStart 的启动函数
     */
    void start();

    /**
     * @brief destrory 对应 onDestrory 的销毁函数
     */
    void destrory();

    /**
     * @brief exit 对应 onExit 的退出通知函数
     */
    void exit();
};
// extern CarmInitializer carm_initializer;

CarmInitializer& getInitializer();
#define carm_initializer getInitializer()