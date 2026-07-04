#pragma once


#include <stdlib.h>
#include <iostream>

#ifdef _WIN32
#define HAVE_STRUCT_TIMESPEC
#define _TIMESPEC_DEFINED
#endif // _WIN32

#include <pthread.h>



#ifndef _WIN32
    #include <unistd.h>
    typedef pthread_mutex_t mutex_type;
#else
    #include <mutex>
    typedef std::mutex mutex_type;
#endif

namespace mlog_mutex{

class LogMutex{
public:
  inline LogMutex();

  // Destructor
  inline ~LogMutex();

  inline void lock();    // Block if needed until free then acquire exclusively
  inline void unlock();  // Release a lock acquired via Lock()
  inline bool tryLock(); // If free, Lock() and return true, else return false

 private:
  mutex_type mutex_;

  volatile bool is_safe_;

  inline void setIsSafe() { is_safe_ = true; }
};

#define SAFE_PTHREAD(fncall, describe)  do {   /* run fncall if is_safe_ is true */  \
  if (is_safe_ && fncall(&mutex_) != 0){          \
    std::cout << "mutex " << describe <<  " failed, mutex maybe not safe." << std::endl;           \
    break;                                        \
  }                                               \
} while (0)

LogMutex::LogMutex(){
  setIsSafe();
  // if (is_safe_ && pthread_mutex_init(&mutex_, NULL) != 0) abort();
#ifndef _WIN32
  if (is_safe_ && pthread_mutex_init(&mutex_, NULL) != 0){
    std::cout << "mutex init failed, mutex not safe." << std::endl;
  }
#endif
}
LogMutex::~LogMutex(){ 
#ifndef _WIN32
    SAFE_PTHREAD(pthread_mutex_destroy, "destory"); 
#endif
}
void LogMutex::lock(){ 
#ifndef _WIN32
    SAFE_PTHREAD(pthread_mutex_lock, "lock"); 
#else
    mutex_.lock();
#endif
}
void LogMutex::unlock(){ 
#ifndef _WIN32
    SAFE_PTHREAD(pthread_mutex_unlock, "unlock"); 
#else
    mutex_.unlock();
#endif
}
bool LogMutex::tryLock(){ 
#ifndef _WIN32
    return is_safe_ ? pthread_mutex_trylock(&mutex_) == 0 : true;
#else
    return mutex_.try_lock();
#endif
}
#undef SAFE_PTHREAD

class LogMutexUtil {
public:
    explicit LogMutexUtil(LogMutex *mu) : mu_(mu) { mu_->lock(); }
    ~LogMutexUtil() { mu_->unlock(); }
private:
    LogMutex * const mu_;
};
}