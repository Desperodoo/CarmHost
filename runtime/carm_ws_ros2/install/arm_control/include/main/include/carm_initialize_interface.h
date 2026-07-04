#pragma once

#include <stdint.h>
/**
 * @brief 控制器系统的启动调度接口，所有需要启动初始化信号以及退出信号的模块必须集成此类
 *  内部定义了启动初始化信号接口 onInitialize； 系统启动信号 onStart； 系统清理信号 onDestrory 以及 系统退出信号 onExit
 *
 *  onStart 是特殊函数接口，onStart 一般模块不做处理，因为系统中的无限循环会在 onStart 中启动。
 *
 *  启动时系统将按此顺序触发 onInitialize -> onStart
 *  退出时系统将按此顺序触发 onExit -> onDestrory
 */
class iInitializable {
  private:
    const uint64_t module_id;
  public:
    iInitializable();
    virtual ~iInitializable();

    uint64_t getId() {
        return module_id;
    }

    /**
     * @brief 系统初始化信号，此信号将在onStart前出发，此信号意在资源初始化，包括文件加载，线程启动等操作，系统在此信号调用后应可以正常运行
     */
    virtual bool onInitialize() {return true;}

    /**
     * @brief 系统启动信号，此信号一般模块严禁使用，系统核心会在此信号触发时启动循环，系统不保证所有模块的onStart信号都会触发，任何用户在任何情况下均不应使用此信号。
     */
    virtual void onStart() {}

    /**
     * @brief 摧毁回收信号，系统退出时的资源回收处理信号，此信号将在系统退出信号触发后触发
     */
    virtual void onDestory() {}

    /**
     * @brief 退出通知，将在系统退出时调用，此信号将在摧毁回收信号前触发
     */
    virtual void onExit() {}

};