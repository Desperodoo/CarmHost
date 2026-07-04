#pragma once
/**
 * @file log_manager.h
 * @author nixiaowei (nixiaowei@cvte.com)
 * @brief 日志打印管理，终端显示风格类似glog，具有表头信息，包括时间戳，信息等级，所在cpp和行号，线程名
 * 信息主体打印参量可设置粗体，表头cpp可设置颜色高亮
 * 具备日志文件输出，日志输出线程为log manager线程，可设置单个文件大小，可设置log文件夹存储大小，超过该设置值时将自动删除最早的文件
 * 日志单文件大小到达设置最大值时，自动切换新的日志文件
 * 具备即时打印和跨线程打印选择，即时打印用于在debug模式下实时打印，打印线程为调用线程，跨线程打印的打印线程为log manager线程，可降低工作线程耗时
 * 可接收iErrorListener监听对象，并在err和warn时进行回调
 * @version 0.1
 * @date 2022-02-24
 *
 * @copyright Copyright (c) 2022
 *
 */
#include <stdarg.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <unordered_map>

#include <iostream>
#include <map>
#include <vector>
#include <deque>
#include <mutex>
#include <thread>
#include "log_def.h"
#include "file_manager.h"
#include "log_mutex.h"
#include "cross_platform_def.h"
// #include "ringbuffer.hpp"
// using namespace std;
// using std::string;

namespace carm
{
#define MAX_MESSAGE_SIZE 1024 * 1024

#define MAX_LOG_CACHE_SIZE 3000
#define MAX_FILE_MSG_CACHE_SIZE 300
#define MAX_FILE_STREAM_SIZE 20

    enum class LogManagerFlag
    {
        NONE = 0,               // 无打印，无输出文件
        PRINT_NORMALLY = 1,     // 普通打印，终端打印在log manager的线程函数threadCycle中进行，频率0.5ms，一般使用该模式减少工作线程耗时
        PRINT_IMMEDIATELY = 2,  // 快速打印，接口调用时立即打印至终端
        PRINT_AND_WRITEOUT = 3, // 在log manager的线程函数threadCycle中打印终端及写出文件，有一定滞后
        WRITEOUT_ONLY           // 仅写出文件，不在终端打印
    };
    /**
     * @brief 错误监听对象
     * 需要监听error和warn的类继承该对象，即可通过接口及时监听错误和警告
     *
     */
    class iErrorListener
    {
    public:
        virtual ~iErrorListener() {}

        virtual void onWarning(const LogMessage &msg) = 0;
        virtual void onError(const LogMessage &msg) = 0;
        virtual void onSuperError(const LogMessage &msg) = 0;
    };

    std::vector<std::string> splitStr(const std::string &str, const std::string &pattern);
    void cleanFolder(const char *folder_dir);
    extern int buildHeader(char *header, int size, LogLevel level, const char *tag, int file_line, bool level_highlight, bool tag_bold, int highLight);
    extern int msgOut(char *des,
               int startIndex,
               int totalSize,
               const char *format,
               va_list list,
               bool msg_bold);
    class CARM_API LogManager
    {
    public:
        std::shared_ptr<FileManager> file_manager;

    private:
        LogLevel log_level_ = LOG_INFO;
        LogLevel log_file_level_ = LOG_INFO;
        LogManagerFlag log_flag = LogManagerFlag::NONE;
        double thread_rate = 1; // ms

        std::thread log_thread;
        bool log_quit_ = false;
        std::thread debug_file_out_thread;
        bool debug_thread_on_ = false;

        iErrorListener *error_listener_ = NULL;
        std::map<std::string, iErrorListener *> error_listener_list_;

        std::mutex file_stream_lock_;
        std::deque<std::string> file_stream_deque_[MAX_FILE_STREAM_SIZE];

        std::mutex file_data_lock_;
        std::deque<std::string> file_msg_;

        mlog_mutex::LogMutex log_mutex_;
        // std::vector<std::string> file_msg_;
        std::vector<std::string> log_msg_;
        // jnk0le::Ringbuffer<std::string, 1024> log_ringbuf_;

        std::mutex error_msg_lock_;
        std::deque<LogMessage> error_msg_deque_;

        bool in_debug_mode_ = false;
        bool tag_bold_ = false;
        bool msg_bold_ = false;
        bool level_highlight = false;
        bool genetate_log_flag_ = false;
        int missed_log_cnt_ = 0;
        bool error_code_print_flag_ = false;

        LogMessage last_err_log_msg_;

        std::mutex ignore_lock_;
        std::unordered_map<std::string, int> ignore_map_;
    private:
        struct HightLightTag
        {
            const char *className;
            int highLightColor = -1;
            HightLightTag(const char *tag) : className(tag) {}
        };
        std::vector<HightLightTag> highlightClass;
        int getTagColor(const char *tag);

        /**
         * @brief 线程函数，通过init设置sleep时间，ms
         * 用于打印信息至终端和写出文件
         */
        // virtual void threadCycle();
        void logThreadFunc();
        void debugLogOutThreadFunc();

    public:
        LogManager();
        ~LogManager();
        /**
         * @brief 接收监听对象
         *
         * @param listener
         */
        void attachErrorListener(iErrorListener *listener);
        void attachErrorListener(const std::string &name, iErrorListener *listener);
        /**
         * @brief 析构时监听类需pop对象，避免对象析构后log manager继续调用
         *
         * @param name
         */
        void popErrorListener(const std::string &name);
        void popErrorListener();

        void registerPrinter(std::function<bool(char *, int&, int&, char, va_list)> func);
        /**
         * @brief init 初始化
         *
         * @param flag log选项
         * @param rate 刷新线程频率，即sleep时间，单位ms
         * @param folder_dir 若设置写出文件，可指定路径
         */
        void init(LogManagerFlag flag = LogManagerFlag::PRINT_NORMALLY, LogLevel lv = LOG_INFO, double rate = 1, std::string folder_dir = "");
        /**
         * @brief Set the Tag Highlight object 设置cpp名字字段高亮
         *
         * @param Tag
         */
        void setTagHighlight(const char *Tag);
        void setTagHighlight(const char *Tag, uint8_t color);
        /**
         * @brief Set the Msg Bold object设置打印信息主体关键字为粗体
         *
         * @param flag
         */
        void setMsgBold(bool flag);
        /**
         * @brief Set the Tag Bold object设置信息表头为粗体
         *
         * @param flag
         */
        void setTagBold(bool flag);
        void setErrorCodePrintFlag(bool flag){error_code_print_flag_ = flag;}
        /**
         * @brief Set the Level Highlight object设置等级字段为粗体
         *
         * @param flag
         */
        void setLevelHighlight(bool flag);
        /**
         * @brief Set the Log Generated object设置是否生成文件，可在init完成设置
         *
         * @param flag
         * @param folder_dir
         */
        void setLogGenerated(bool flag = true, std::string folder_dir = "");
        /**
         * @brief Set the Log File Level object
         *
         * @param lv 设置log文件写出等级，
         */
        void setLogFileLevel(LogLevel lv) { log_file_level_ = lv; }
        /**
         * @brief 格式化字符串，增加表头信息
         *
         * @param file_name
         * @param file_line
         * @param lv
         * @param msg
         * @param ...
         * @return std::string
         */
        std::string formatMsgs(const char *file_name, int file_line, LogLevel lv, const char *msg, ...);
        std::string formatMsgs(const char *msg, ...);
        std::string formatMsgs(const char *msg, va_list var_list);
        /**
         * @brief log，一般信息打印接口，等级为LOG_INFO或LOG_WARNING，建议使用宏minfo, mwarn调用
         *
         * @param file_name 表头信息，cpp名（__FILE__），也可传入自定义字符串
         * @param file_line 打印所在行（__LINE__）
         * @param lv 信息等级 INFO WARM
         * @param msg 信息主体
         * @param ...
         */
        void log(const char *file_name, int file_line, LogLevel lv, const char *msg, ...); //__attribute__((format(printf,5,6)));
        /**
         * @brief err 错误信息打印接口，等级为LOG_ERROR,建议使用宏merr调用, 回调监听对象onError接口
         *
         * @param file_name 表头信息，cpp名（__FILE__），也可传入自定义字符串
         * @param file_line 打印所在行（__LINE__）
         * @param err_code 错误码，在log_def中定义
         * @param msg 信息主体
         * @param ...
         */
        void err(const char *file_name, int file_line, CarmErrorCode err_code, const char *msg, ...);
        void err_record(const char *file_name, int file_line, const char *msg, ...);
        /**
         * @brief superErr 严重错误信息打印接口，与err没什么区别，回调监听对象onSuperErr
         *
         * @param file_name 表头信息，cpp名（__FILE__），也可传入自定义字符串
         * @param file_line 打印所在行（__LINE__）
         * @param err_code 错误码，在log_def中定义
         * @param msg 信息主体
         * @param ...
         */
        void superErr(const char *file_name, int file_line, CarmErrorCode err_code, const char *msg, ...);
        /**
         * @brief 清除全局错误标识
         *
         */
        void reset();
        /**
         * @brief 清空log文件夹
         *
         */
        void clearLogFile();
        /**
         * @brief 清空指定文件夹
         *
         * @param folder_name
         */
        void clearFolder(const char *folder_name);
        /**
         * @brief Create a New File object新建文件数据流
         *
         * @param file_name
         * @param index 指定数据流索引号
         * @return int
         */
        int createNewFile(const char *file_name, int index);
        /**
         * @brief 关闭数据流
         *
         */
        int closeFile(int index);
        /**
         * @brief 向指定数据流写数据
         *
         * @param index
         * @param msg
         * @param ...
         */
        void writeFile(int index, const char *msg, ...);
        /**
         * @brief Get the Log Folder Size object获取文件夹数据大小
         *
         * @param folder_name
         * @return long long int
         */
        long long int getLogFolderSize(const char *folder_name);
        /**
         * @brief Get the Error Cache object获取错误历史
         *
         * @param err_queue
         */
        void getErrorCache(std::deque<LogMessage> &err_queue);

        const LogMessage& getLastErrLogMsg(){return last_err_log_msg_;}
        /**
         * @brief Set the Log File Max Size object
         * 设置单个log文件大小，单位兆M
         *
         * @param size
         */
        void setLogFileMaxSize(int mega_bytes);
        /**
         * @brief Set the Log Folder Max Size object
         * 设置log文件夹大小，单位兆M
         * @param size
         */
        void setLogFolderMaxSize(int mega_bytes);
        /**
         * @brief Set the Ignore object
         * 
         * @param tag 文件名，该文件下的log将被忽略
         * @param ignore 是否忽略
         */
        void setIgnore(const std::string &tag, bool ignore);
    public:
        /**
         * @brief 打印数组，支持普通数组，array， vector
         *
         * @tparam ArrayType
         * @param file_name
         * @param file_line
         * @param lv
         * @param identifier 标识
         * @param arr 数组
         * @param size 打印的数组个数
         */
        template <class ArrayType>
        void printArray(const char *file_name, int file_line, LogLevel lv, const char *identifier, const ArrayType &arr, int size, const char *arr_interval_char = ", ")
        {
            std::string arr_str;
            std::stringstream ss;
            for (int i = 0; i < size; i++)
            {
                ss.str("");
                ss << ((arr[i] > 1e6)? std::scientific : std::fixed)<< std::setprecision(6) << arr[i];
                arr_str += ss.str();
                arr_str = (i < size - 1) ? (arr_str + std::string(arr_interval_char)) : arr_str;
            }
            log(file_name, file_line, lv, "%s : %s", identifier, arr_str.c_str());
        }
        template <class ArrayType>
        void writeArray(int index, const ArrayType &arr, int size)
        {
            std::string arr_str;
            std::stringstream ss;
            for (int i = 0; i < size; i++)
            {
                ss.str("");
                ss << ((arr[i] > 1e6)? std::scientific : std::fixed)<< std::setprecision(12) << arr[i];
                arr_str += ss.str();
                arr_str = (i < size - 1) ? (arr_str + ",") : arr_str;
            }
            writeFile(index, arr_str.c_str());
        }

    private:
        bool log(LogLevel lv, char *logMsg);
        void logProcess();
        carm::LogLevel getMsgLogLevel(const std::string &msg);
    };
    extern bool carm_controller_error; // 控制器全局错误标识
    extern bool task_flow_error;       // 任务流程软件全局错误标识

    LogManager &getLogInstance();
}

// using namespace carm;

#define mlog carm::getLogInstance()

// 日志打印接口宏
#ifndef _WIN32
#define mdbug(msg...) (mlog.log(__FILE__, __LINE__, carm::LOG_DEBUG, msg, ##msg))
#define minfo(msg...) (mlog.log(__FILE__, __LINE__, carm::LOG_INFO, msg, ##msg))
#define mwarn(msg...) (mlog.log(__FILE__, __LINE__, carm::LOG_WARNING, msg, ##msg))
#define merr(err_code, msg...) (mlog.err(__FILE__, __LINE__, err_code, msg, ##msg))
#define super_err(err_code, msg...) (mlog.superErr(__FILE__, __LINE__, err_code, msg, ##msg))
#define print_array(msg, arr, size) (mlog.printArray(__FILE__, __LINE__, carm::LOG_INFO, msg, arr, size))
#define mformat(msg...) (mlog.formatMsgs(__FILE__, __LINE__, carm::LOG_INFO, msg, ##msg))
#else
#define mdbug(msg,...) (mlog.log(__FILE__, __LINE__, carm::LOG_DEBUG, msg, __VA_ARGS__))
#define minfo(msg,...) (mlog.log(__FILE__, __LINE__, carm::LOG_INFO, msg, __VA_ARGS__))
#define mwarn(msg,...) (mlog.log(__FILE__, __LINE__, carm::LOG_WARNING, msg,__VA_ARGS__))
#define merr(err_code, msg,...) (mlog.err(__FILE__, __LINE__, err_code, msg, __VA_ARGS__))
#define super_err(err_code, msg,...) (mlog.superErr(__FILE__, __LINE__, err_code, msg,__VA_ARGS__))
#define print_array(msg, arr, size) (mlog.printArray(__FILE__, __LINE__, carm::LOG_INFO, msg, arr, size))
#define mformat(msg,...) (mlog.formatMsgs(__FILE__, __LINE__, carm::LOG_INFO, msg, __VA_ARGS__))
#endif

// #define mrecord(msg...) (mlog.err_record(__FILE__, __LINE__, msg, ##msg))
