#pragma once

#ifndef _WIN32

#include <dirent.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <sys/stat.h>
#define stat_func(path, buf) lstat(path, buf)
#define stat_struct struct stat
#define log_sleep(t) (usleep(t))

#define CARM_API 

#else // _WIN32

#include <direct.h>
#include <thread>

#ifndef _WIN32_WINNT
#define _WIN32_WINNT _WIN32_WINNT_WIN8
#endif

#define stat_func(path, buf) _stat(path, buf)
#define stat_struct struct _stat64i32

#define HAVE_STRUCT_TIMESPEC
#define _TIMESPEC_DEFINED
#define PR_GET_NAME 0
static void prctl(int op, char* text) {
    text[0] = 'w';
    text[1] = 'i';
    text[2] = 'n';
    text[3] = '\0';
}
static void usleep(double usec) {
    std::this_thread::sleep_for(std::chrono::microseconds((int)usec));
    // LARGE_INTEGER frequency;
    // LARGE_INTEGER startCount, endCount;
    // double elapsedMicroseconds;

    // // 获取计数器的频率
    // QueryPerformanceFrequency(&frequency);

    // // 获取开始的计数器值
    // QueryPerformanceCounter(&startCount);

    // // 计算应该经过的计数值
    // LONGLONG delayCounts = static_cast<LONGLONG>(frequency.QuadPart * (usec / 1e6));

    // do {
    //     // 获取现在的计数器值
    //     QueryPerformanceCounter(&endCount);

    //     // 计算经过的计数值
    //     elapsedMicroseconds = (endCount.QuadPart - startCount.QuadPart) * 1e6 / frequency.QuadPart;

    //     // 如果经过的时间小于需要的延迟时间，则继续等待
    // } while (elapsedMicroseconds < usec);
}
#define log_sleep(t) (usleep(t))

#ifdef CARM_API_EXPORTS
#define CARM_API __declspec(dllexport)
#else
#define CARM_API __declspec(dllimport)
#endif

#endif // _WIN32