#pragma once

#include <string>
#include <chrono>
#include <cstring>

#ifdef _WIN32
#define _WIN32_WINNT _WIN32_WINNT_WIN8
#include <Windows.h>
#define _TIMESPEC_DEFINED
#define HAVE_STRUCT_TIMESPEC
// #include "pthread.h"

#define BILLION (1E9)
#define CLOCK_REALTIME 0
static bool g_first_time = 1;
static LARGE_INTEGER g_counts_per_sec;

#endif
namespace log_time
{
#define us2ns(a) ((a)*1000.0)
#define ms2us(a) ((a)*1000.0)
#define s2ms(a) ((a)*1000.0)
#define min2s(a) ((a)*60.0)
#define s2min(a) (double(a) / 60.0)
#define ms2s(a) (double(a) / 1000.0)
#define us2ms(a) (double(a) / 1000.0)
#define ns2us(a) (double(a) / 1000.0)

#define TIME_SPEC_INT_MAX 1000000000

// using namespace std;

/**************************/
/********** Time **********/
/**************************/
#define FORMATTED_TIME_LEN 19
#define OLD_FORMATTED_TIME_LEN 16

  struct TimeUnit
  {
    /*** [YYYY/MM/DD HH:MM] ***/
  private:
    std::string nbr2Text2(int nbr);
    std::string nbr2Text4(int nbr);

  public:
    unsigned year;
    unsigned month;
    unsigned date;
    unsigned hour;
    unsigned min;
    unsigned sec;
    unsigned u_sec;

    TimeUnit();
    TimeUnit(const std::tm *that);
    /*** [YYYY/MM/DD HH:MM] ***/
    TimeUnit(const char *t);
    void operator=(const std::tm *that);
    void print();
    bool operator>(const TimeUnit &that);
    bool operator>=(const TimeUnit &that);

    bool operator<(const TimeUnit &that);
    bool operator<=(const TimeUnit &that);

    bool operator==(const TimeUnit &that);

    /**
     * @brief operator -
     * @param that
     * @return 返回计算后的时间差(绝对值)
     */
    TimeUnit operator-(const TimeUnit &that);

    /*** [YYYY/MM/DD HH:MM:SS] ***/
    std::string toString();

    /*** [YYYY_MM_DD-HH:MM:SS] ***/
    std::string toFileName();
    /*** [YYYY_MM_DD] ***/
    std::string toDate();

    /*** [HH:MM:SS] ***/
    std::string toSimpleString();

    bool isValid();

    TimeUnit getDateTimeAbValue(const TimeUnit &subtractor, const TimeUnit &minuend);
  };

  // void updateRefStart();
  TimeUnit getCurTime();
  std::string getTimeStamp(int type = 0);
  long int getCurTimeUsec();
  std::string getSecondStr();

  /*** [YYYY/MM/DD HH:MM:SS] ***/
  TimeUnit getFromText(const char *t);
  TimeUnit getFromText(const std::string &text);

  /***************************/
  /********** Timer **********/
  /***************************/
  struct TimerUnit
  {
    timespec start, end;
    double duration_ms = -1;
    bool isValid = false;
    TimerUnit();
    TimerUnit &operator=(const TimerUnit &that)
    {
      memcpy(&start, &that.start, sizeof(timespec));
      memcpy(&end, &that.end, sizeof(timespec));
      duration_ms = that.duration_ms;
      isValid = that.isValid;
      return *this;
    }
  };

  /**
   * @brief Start a Given Timer, Mark current time as the start time
   * @param timer
   */
  void timer_start(TimerUnit &timer);

  /**
   * @brief Cycle a Timer, Will calculate cycle time which could be access through duration_ms
   *  - Timer must be started using STS_TimerStart, otherwise undefined behaviour
   * @param timer
   */
  void timer_cycle(TimerUnit &timer);

  /**
   * @brief End a Given Timer, Will calculate duration from start, value = duration_ms
   *  - Timer must be started using STS_TimerStart, otherwise undefined behaviour
   *  - Consequtive calls to STS_TimerEnd would result in duration update base on initial timer start
   * @param timer
   */
  void timer_end(TimerUnit &timer);

}