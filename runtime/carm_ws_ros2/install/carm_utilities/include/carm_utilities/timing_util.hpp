#pragma once

#include "log_time.h"
#include "log_manager.h"
#include "log_mutex.h"

namespace carm
{
    /**
     * @brief 用于单线程连续计时，可用于排查线程关键接口耗时
     * 依赖: mlog
     * 
     */
    class TimingUtil
    {
    private:
        log_time::TimerUnit timer;   //计时器，mlog
        std::deque<std::pair<std::string, double>> timing_deque;    //节点耗时队列
        double last_duration;   //最近一次时间
        mlog_mutex::LogMutex mutex;
        bool writeout = false;
        std::string file_path;
        std::ofstream file_stream;
    public:
        /**
         * @brief Construct a new Timing Util object
         * 
         * @param start 是否启动计时器
         */
        TimingUtil(bool start = true)
        {
            last_duration = 0;
            if (start)
            {
                log_time::timer_start(timer);
            }
        }
        ~TimingUtil() {}
        /**
         * @brief 启动计时器
         * 
         */
        void setWriteOut(bool flag, const std::string &path)
        {
            file_path = path;
            writeout = flag;
            minfo("write out flag %b, path %s", writeout, file_path.c_str());
            if(writeout)
            {
                if(file_stream.is_open())
                {
                    file_stream.close();
                }
                file_stream.open(file_path, std::ios::out);
            }
            else{
                if(file_stream.is_open())
                {
                    file_stream.close();
                }
            }
        }
        void start()
        {
            last_duration = 0;
            timer.duration_ms = 0;
            log_time::timer_start(timer);
        }
        /**
         * @brief 重启计时器，复用
         * 
         */
        void restart()
        {
            mutex.lock();
            timing_deque.clear();
            mutex.unlock();
            start();
        }
        /**
         * @brief 计时
         * 
         * @param node_id 记录节点关键词，方便索引
         */
        void timing(const std::string &node_id)
        {
            log_time::timer_end(timer);
            double duration = timer.duration_ms - last_duration;
            std::pair<std::string, double> item(node_id, duration);
            mutex.lock();
            timing_deque.push_back(item);
            mutex.unlock();
            last_duration = timer.duration_ms;
        }
        double duration(const std::string &node_id)
        {
            log_time::timer_end(timer);
            double duration = timer.duration_ms - last_duration;
            last_duration = timer.duration_ms;
            return duration;
        }
        /**
         * @brief 总耗时
         * 
         * @return double 
         */
        double totalDurations()
        {
            log_time::timer_end(timer);
            return timer.duration_ms;
        }
        /**
         * @brief 打印所有耗时
         * 
         * @param limit_ms 总耗时大于该值时打印
         * @param tag 耗时数据所属
         * @param color 颜色
         */
        void print(double limit_ms, const std::string &tag = "", const std::string &color = "none", carm::LogLevel level = carm::LogLevel::LOG_INFO)
        {
            log_time::timer_end(timer);
            if (timer.duration_ms > limit_ms)
            {
                mlog.log(__FILE__, __LINE__, level, "****************** %s *******************", tag.c_str());
                mlog.log(__FILE__, __LINE__, level, "total durations %f ms", timer.duration_ms);
                mutex.lock();
                int i = 0;
                std::string timestamp = log_time::getTimeStamp();
                if(writeout && file_stream.is_open())
                {
                    file_stream << timestamp << "," << std::to_string(timer.duration_ms) << ",";
                }
                for (auto &time : timing_deque)
                {
                    mlog.log(__FILE__, __LINE__, level, "%c%s : %f ms", color.c_str(), time.first.c_str(), time.second);
                    if(writeout && file_stream.is_open())
                    {
                        file_stream << std::to_string(time.second);
                        if(i < timing_deque.size() - 1)
                        {
                            file_stream << ",";
                        }
                        else{
                            file_stream << std::endl;
                        }
                    }
                    i++;
                }
                mutex.unlock();
                mlog.log(__FILE__, __LINE__, level, "******************************");
            }
        }
    };
}