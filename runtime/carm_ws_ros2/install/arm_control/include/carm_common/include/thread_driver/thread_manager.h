#pragma once

#include <pthread.h>
#include "thread_driver/thread_driver.h"

class ThreadManager{
private:
    static void* H_ThreadFunc ( void* arg );
    static void* M_ThreadFunc ( void* arg );
    static void* L_ThreadFunc ( void* arg );
    pthread_t high_level_thread;
    pthread_t mid_level_thread;
    pthread_t low_level_thread;

    bool h_thread_running = false;
    bool m_thread_running = false;
    bool l_thread_running = false;

    bool h_thread_stop = false;
    bool m_thread_stop = false;
    bool l_thread_stop = false;

    double h_sleep_ms = 10;      /* Default Thread Sleep time */
    // double h_sleep_ms = 5;      /* Default Thread Sleep time */
    double m_sleep_ms = 20;      /* Default Thread Sleep time */
    double l_sleep_ms = 50;      /* Default Thread Sleep time */
public:
    ThreadManager ();
    ~ThreadManager();
    
    static ThreadManager& getThreadManager(){
        static ThreadManager t_manager;
        return t_manager;
    }
    void setThreadSleep ( double sleep_ms, int level_id );

    bool start_thread();
    bool start_thread(int level);
    void stop_thread();
    void join_thread();
    void detach_thread();
    void kill_thread();

};
#define thread_manager_global ThreadManager::getThreadManager()



