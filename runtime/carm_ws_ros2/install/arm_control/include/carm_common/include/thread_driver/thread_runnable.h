#pragma once

#include <stdint.h>

class ForegroundDriver;
class BackgroundDriver;
class MainThreadDriver;

/**
 * @brief 前台运行基类，提供模块在前台运行的接口 fRun
 *  继承后填充在 fRun 中的逻辑会在前台周期性调用
 */
class ForegroundRunnable {
  private:
    const uint64_t myID;
    ForegroundDriver& dr;
  public:
    ForegroundRunnable ( ForegroundDriver& d );
    virtual ~ForegroundRunnable();
    uint64_t getID();
    virtual void fRun() = 0;
    virtual void execTimeInfo() {}
};

/**
 * @brief 后台运行基类，提供模块在后台运行的接口 bRun
 *  继承后填充在 bRun 中的逻辑会在后台周期性调用
 */
class BackgroundRunnable {
  private:
    const uint64_t myID;
    BackgroundDriver& dr;
  public:
    BackgroundRunnable ( BackgroundDriver& d );
    virtual ~BackgroundRunnable() ;
    uint64_t getID();
    virtual void bRun() = 0;
};

/**
 * @brief 主线程运行基类，提供模块在主线程运行的接口 mRun
 *  继承后填充在 mRun 中的逻辑会在主线程周期性调用
 */
class MainThreadRunnable {
  private:
    const uint64_t myID;
    MainThreadDriver& dr;
  public:
    MainThreadRunnable ( MainThreadDriver& d );
    virtual ~MainThreadRunnable();
    uint64_t getID() ;
    virtual void mRun() = 0;
};


