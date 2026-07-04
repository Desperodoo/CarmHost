#pragma once 

#include <vector>
#include <functional>
#include <mutex>
#include "log_def.h"

namespace carm{
    class ErrorWarnMonitor{
    private:
        std::mutex mutex_;
        std::vector<std::vector<LogMessage>> err_log_queue_;
        std::vector<LogMessage> common_err_log_queue_;
        std::vector<int> err_flag_;
        std::function<void(int, const LogMessage&)> err_listener_;
    public:
        static ErrorWarnMonitor& getInstance(){
            static carm::ErrorWarnMonitor a;
            return a;
        }
        void init(int size){
            err_log_queue_.resize(size);
            err_flag_.resize(size, 0);
        }
        void attachErrorListener(std::function<void(int, const LogMessage&)> listener){
            err_listener_ = listener;
        }
        void onException(const LogMessage& log);
        void clearErrorflag(int index);
        bool isError(int index);
        int getErrorWarn(LogMessage& log);
        int getErrorWarn(int index, LogMessage& log);
        int getSize(){
            return err_log_queue_.size();
        }

        void onError(int index, const char *file_name,
                    int file_line,
                    CarmErrorCode err_code,
                    const char *msg, ...);
        void onWarning(int index, const char *file_name,
                    int file_line,
                    const char *msg, ...);
    private:
        ErrorWarnMonitor();
        ~ErrorWarnMonitor();

        void setError(int index, const LogMessage& log);
        void setCommonError(const LogMessage& log);
    };
}

#define err_warn_monitor_global carm::ErrorWarnMonitor::getInstance()
#define mmerr(index, err_code, msg...) (err_warn_monitor_global.onError(index, __FILE__, __LINE__, err_code, msg, ##msg))
#define mmwarn(index, msg...) (err_warn_monitor_global.onWarning(index, __FILE__, __LINE__, msg, ##msg))