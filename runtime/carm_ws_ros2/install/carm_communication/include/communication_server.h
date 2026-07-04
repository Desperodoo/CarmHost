#pragma once

#include "carm_utilities/data_queue.hpp"
#include "server_basic_interface.hpp"
#include "log_time.h"
#include <jsoncpp/json/json.h>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <mutex>

namespace carm
{
    class CommunicationServer
    {
    public:
        CommunicationServer();
        ~CommunicationServer();

        /**
         * @brief 设置一种服务端通讯方式，需与客户端一致
         * 
         * @param handle 
         */
        void setServerHandle(std::shared_ptr<BasicServerInterface> handle);
        std::shared_ptr<BasicServerInterface> getServerHandle(){return com_handle_;}

        /**
         * @brief 初始化服务端通讯
         * 
         * @param port 
         * @return int 
         */
        int initialize(int port = -1);
        /**
         * @brief 程序退出时调用，释放资源
         * 
         */
        void terminate();
        /**
         * @brief 服务端接收到数据后的回调函数，用于监听服务端接收的数据
         * 
         * @param func 
         */
        void registerRawDataBroadcastFunc(std::function<std::string(const std::string &)> func);
        /**
         * @brief 监听连接情况
         * 
         * @param func 
         */
        void registerConnectionListener(std::function<void(bool)> func);
        /**
         * @brief 注册主动广播函数
         * 
         * @param func 该函数用于打包需要广播的数据
         * @param rate_ms 广播数据的频率 ms
         */
        void registerBroadcastFunc(std::function<std::string(void)> func, double rate_ms);

        /**
         * @brief 通讯端通知连接情况
         * 
         * @param flag 
         */
        void connectionNotify(bool flag);
        /**
         * @brief 发送数据
         * 
         * @param msg 
         */
        void sendMsg(const std::string &msg);
        /**
         * @brief 通讯端接收到数据后的回调函数，用于监听通讯端接收的数据
         * 
         * @param msg 
         */
        void recieveMsgCallback(const std::string &msg);
        /**
         * @brief 是否有连接
         * 
         * @return true 
         * @return false 
         */
        bool hasConnection() { return has_connection_; }
        /**
         * @brief 设置消息通过网络端口发送的频率，与主动广播频率不同，该频率最终确定消息发出的频率，主动广播的频率需大于该频率
         * 注意，该接口必须在设置了通讯方法后使用
         * 
         * @param rate_ms 
         */
        void setSendRate(double rate_ms);
        /**
         * @brief 设置消息通过网络端口接收的频率
         * 注意，该接口必须在设置了通讯方法后使用
         * 
         * @param rate_ms 
         */
        void setRecvRate(double rate_ms);

        void setBroadcastRate(double rate_ms);

        bool isTerminate(){return communication_stop_;}
    public:
        void registerBroadcastListener(std::function<void(const std::string &)> func){
            broadcast_listener_ = func;
            std::unique_lock<std::mutex> lock(broadcast_mutex_);
            broadcast_cv_.notify_all();
        }
    private:
        void broadcastAutomaticFunc();

    private:
        DataQueue<std::string> send_queue_;
        DataQueue<std::string> recv_queue_;
        bool communication_stop_ = false;
        std::shared_ptr<BasicServerInterface> com_handle_ = nullptr;

        std::mutex recv_mutex;
        std::vector<std::function<std::string(const std::string &)>> raw_data_listener_;
        std::vector<std::function<void(bool)>> connection_listener_;
        int port_;

        bool has_connection_ = false;

        std::function<std::string(void)> broadcast_func_;
        double broadcast_rate_ = 10;
        double send_rate_ = 0;
        double recv_rate_ = 0;
        std::thread broadcast_thread_;
        std::mutex broadcast_mutex_;
        std::condition_variable broadcast_cv_;

        std::function<void(const std::string &)> broadcast_listener_ = nullptr;

        log_time::TimerUnit send_timer;

    };
}