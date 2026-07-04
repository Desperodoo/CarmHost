#pragma once

#include <vector>
#include "thread_runnable.h"
#include "log_time.h"

#define INIFINITY_LOOP 1
/**
 * @brief forgroundCounter 系统层面的前台计数
 */
extern uint64_t forgroundCounter;

/**
 * @brief 前台运行模块的驱动储存结构，除模块指针外，还包含与模块绑定的计时器
 */
struct ForegroundBundle {
    ForegroundRunnable* runnables;
    log_time::TimerUnit runningTimer;
};

/**
 * @brief 前台线程的驱动函数
 */
class ForegroundDriver {
  private:
    std::vector<ForegroundBundle> runnables;
    bool enableExecutionTimeMonitor = false;
    double maxTime = 0;
    uint64_t maxCycle = 0;
    ForegroundRunnable* maxRunnable = NULL;
  public:
    log_time::TimerUnit timer;
    ForegroundDriver();
    ~ForegroundDriver();
    void attach ( ForegroundRunnable* item );
    void detach ( ForegroundRunnable* item ) {
        for ( std::vector<ForegroundBundle>::iterator i = runnables.begin(); i != runnables.end(); i++ ) {
            if ( item->getID() == i->runnables->getID() ) {
                runnables.erase ( i );
                return;
            }
        }
    }

    void cycle ( double deltaT );
    void enableTimeMonitoring();
    void disableTimeMonitoring();
};

/**
 * @brief forgroundCounter 系统层面的后台计数
 */
extern uint64_t backgroundCounter;

/**
 * @brief 后台运行模块的驱动储存结构，除模块指针外，还包含与模块绑定的计时器
 */
struct BackGroudBundle {
    BackgroundRunnable* runnables;
    log_time::TimerUnit runningTimer;
};

/**
 * @brief 后台线程的驱动函数
 */
class BackgroundDriver {
  private:
    std::vector<BackGroudBundle> runnables;
  public:
    log_time::TimerUnit timer;
    BackgroundDriver();
    void attach ( BackgroundRunnable* item );
    void detach ( BackgroundRunnable* item ) {
        for ( std::vector<BackGroudBundle>::iterator i = runnables.begin(); i != runnables.end(); i++ ) {
            if ( item->getID() == i->runnables->getID() ) {
                runnables.erase ( i );
                return;
            }
        }
    }

    void cycle ( double deltaT );
};

/**
 * @brief 后台线程的驱动函数，主线程不关心运行时间，驱动直接挂载运行模块
 */
class MainThreadDriver {
  private:
    std::vector<MainThreadRunnable*> runnables;
  public:
    MainThreadDriver();
    void attach ( MainThreadRunnable* item );
    void detach ( MainThreadRunnable* item ) {
        for ( std::vector<MainThreadRunnable*>::iterator i = runnables.begin(); i != runnables.end();
                i++ ) {
            if ( item->getID() == ( *i )->getID() ) {
                runnables.erase ( i );
                return;
            }
        }
    }

    void cycle ( double deltaT );
};

ForegroundDriver& getForeground();
BackgroundDriver& getBackground();
MainThreadDriver& getMainthread();

#define foreground getForeground()
#define background getBackground()
#define mainthread getMainthread()

