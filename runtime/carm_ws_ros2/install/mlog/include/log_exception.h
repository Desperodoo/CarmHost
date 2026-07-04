#pragma once

#include <string>
#include "log_def.h"
#include <exception>    
namespace carm{
    class LogException{
    private:
        std::string msg_;
        int code_;
        int sub_code_;
    public:
        LogException(){}
        // template <typename... Args>
        LogException(CarmErrorCode code, const char *msg, ...){
            code_ = static_cast<int>(code);
            va_list args;
            va_start(args, msg);
            msg_ = mlog.formatMsgs(msg, args);
            va_end(args);
        }
        LogException(int code, const std::string& msg):msg_(msg), code_(code){}
        LogException(CarmErrorCode code, const std::string& msg):msg_(msg), code_(static_cast<int>(code)){}
        LogException(int code, int sub_code, const std::string& msg):msg_(msg), code_(code), sub_code_(sub_code){}
        LogException(CarmErrorCode code, int sub_code, const std::string& msg):msg_(msg), code_(static_cast<int>(code)), sub_code_(sub_code){}
        const std::string& msg() const {return msg_;}
        CarmErrorCode code() const {return (CarmErrorCode)code_;}
        int subCode() const {return sub_code_;}

        void setException(int code, const char *msg, ...){
            code_ = code;
            va_list args;
            va_start(args, msg);
            msg_ = mlog.formatMsgs(msg, args);
            va_end(args);
        }
    };
}