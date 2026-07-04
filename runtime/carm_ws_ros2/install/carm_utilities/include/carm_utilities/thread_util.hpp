#pragma once
#include <unistd.h>
#include <stdio.h>
#include <iostream>
#include <string>

#ifndef _WIN32
#include <sys/prctl.h>
#else
#define HAVE_STRUCT_TIMESPEC
#define _TIMESPEC_DEFINED
#define PR_SET_NAME 0
#endif // _WIN32
#include "cross_platform_def.h"
#define ms2us(a) ((a)*1000.0)

#include <pthread.h>
/**
 * @brief 
 *  在 threadcycle 中填充的内容将在该线程上运行
 *  通过 startThread 提供线程启动
 *  通过 stopThread 停止该线程
 *
 * 线程默认sleep 50ms，此延迟可通过 setThreadSleep 调整
 */
namespace carm
{
    class CARM_API ThreadUnit
    {
    private:
        // static void* ThreadFunc ( void* arg );
        bool threadRunning = false;
        bool needToStop = false;
        pthread_t thread;
        double sleep_ms = 50; /* Default Thread Sleep time */
    protected:
        const std::string TAG = "";
        virtual void threadCycle() = 0;

        static void *ThreadFunc(void *arg)
        {
#ifndef _WIN32
            prctl(PR_SET_NAME, static_cast<ThreadUnit *>(arg)->TAG.c_str(), 0, 0, 0);
#endif
            static_cast<ThreadUnit *>(arg)->threadRunning = true;

            // std::cout << "ThreadFunc run" << std::endl;

            while (!static_cast<ThreadUnit *>(arg)->needToStop)
            {
                static_cast<ThreadUnit *>(arg)->threadCycle();
#ifndef _WIN32
                usleep(ms2us(static_cast<ThreadUnit *>(arg)->sleep_ms));
#else
                log_sleep(ms2us(static_cast<ThreadUnit*>(arg)->sleep_ms));
#endif
            }
            // std::cout << "ThreadFunc quit" << std::endl;
            static_cast<ThreadUnit *>(arg)->threadRunning = false;

            pthread_exit(NULL);

            return NULL;
        }

    public:
        //////////////////////////////////////////////////////////////////////

        ThreadUnit(const char *classTag) : TAG(classTag)
        {
            printf("%s\n", TAG.c_str());
        }
        ThreadUnit() {}
        ~ThreadUnit()
        {
            stop_thread();
        }
        bool isThreadRunning()
        {
            return threadRunning;
        }
        void setThreadSleep(double sleep_ms)
        {
            if (sleep_ms <= 0)
            {
            }

            this->sleep_ms = sleep_ms;
        }
        bool startThread()
        {
            return start_thread();
        }
        bool stopThread()
        {
            return stop_thread();
        }
        bool start_thread()
        {
            printf("start %s\n", TAG.c_str());
            if (threadRunning)
            {
                return true;
            }

            if (pthread_create(&thread, NULL, ThreadUnit::ThreadFunc, this) != 0)
            {
                return false;
            }
            else
            {
                threadRunning = true;
                needToStop = false;
            }
            return true;
        }

        bool stop_thread()
        {
            if (threadRunning)
            {
                needToStop = true;
                // std::cout << "ThreadUnit::stop_thread" << std::endl;
                pthread_join(thread, NULL);
                threadRunning = false;
                return true;
            }
            else
            {
                return false;
            }
        }
    };
}
