#pragma once

#include <glog/logging.h>

#include <filesystem>
#include <string>

namespace carm {
// glog logger helper
class Logger {
public:
    // 初始化日志系统
    static void Initialize(const std::string& program_name, const std::string& log_dir = "logs") {
        if (initialized_) {
            return;
        }

        // 创建日志目录
        try {
            if (!log_dir.empty()) std::filesystem::create_directories(log_dir);
        } catch (const std::exception& e) {
            LOG(ERROR) << "Failed to create log directory: " << e.what();
        }

        // 初始化glog
        google::InitGoogleLogging(program_name.c_str());

        // 设置日志输出目录
        FLAGS_log_dir = log_dir;

        // 设置日志文件前缀
        FLAGS_log_prefix = true;

        // 设置时间戳格式
        // FLAGS_timestamp_in_logfile_name = true;

        // 设置日志缓冲
        FLAGS_logbufsecs = 0;  // 立即刷新

        // 设置最大日志文件大小(MB)
        FLAGS_max_log_size = 100;

        // 设置是否输出到stderr
        FLAGS_logtostderr = false;
        FLAGS_alsologtostderr = !log_dir.empty();  // 同时输出到stderr和文件

        // 设置不同级别日志的颜色
        FLAGS_colorlogtostderr = true;

        // 设置最小日志级别
        FLAGS_minloglevel = google::GLOG_INFO;

        // 设置FATAL日志时是否中止程序
        // FLAGS_abort_on_fatal_log = true;

        initialized_ = true;

        LOG(INFO) << "Logger initialized, log directory: " << log_dir;
    }

    // 关闭日志系统
    static void Shutdown() {
        if (initialized_) {
            google::ShutdownGoogleLogging();
            initialized_ = false;
        }
    }

    // 设置日志级别
    static void SetLogLevel(int level)  // 0=INFO, 1=WARNING, 2=ERROR, 3=FATAL
    {
        FLAGS_minloglevel = level;
    }

    // 设置日志输出到控制台
    static void SetLogToStderr(bool log_to_stderr) {
        FLAGS_logtostderr = log_to_stderr;
        FLAGS_alsologtostderr = log_to_stderr;
    }

    // 设置日志文件最大大小(MB)
    static void SetMaxLogSize(int max_size_mb) { FLAGS_max_log_size = max_size_mb; }

private:
    static bool initialized_;
};
}  // namespace carm
