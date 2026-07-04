#pragma once
#include <string>
#include <vector>
#include <map>
#include <deque>
#include <functional>

#include "log_mutex.h"
#include "log_manager.h"

class TcpServerBroadcaster
{
private:
    int listener_id = 1;
    std::map<int, std::function<void(int, const std::string &)>> state_listeners_;
    mlog_mutex::LogMutex state_lock_;
    bool stop_broadcast_ = false;
    std::vector<int> listeners_to_pop_;
    bool quit_ = false;

    mlog_mutex::LogMutex data_mutex_;

    std::deque<std::string> send_msgs_deuqe_;

    bool is_connected_ = false;

    std::thread broadcast_thread_;

    std::function<void(bool)> connection_notify;
public:
    TcpServerBroadcaster() {
        broadcast_thread_ = std::thread(std::bind(&TcpServerBroadcaster::threadFunc, this));
    }
    ~TcpServerBroadcaster()
    {
        quit();
        if(broadcast_thread_.joinable()){
            broadcast_thread_.join();
        }
        state_listeners_.clear();
    }
    static TcpServerBroadcaster &getInstance()
    {
        static TcpServerBroadcaster b;
        return b;
    }
    /**
     * @brief 退出发布
     *
     */
    void quit() { quit_ = true; }

    void notifyConnectionState(){
        if(state_listeners_.size() == 0){
            if(connection_notify){
                connection_notify(false);
            }
        }
        else{
            if(connection_notify){
                connection_notify(true);
            }
        }
    }
    /**
     * @brief 添加监听者
     *
     * @param func
     * @param socket_fd
     * @return std::string
     */
    std::string attachListener(std::function<void(int socket_fd, const std::string &)> func, int socket_fd)
    {
        mlog_mutex::LogMutexUtil lock(&state_lock_);
        std::string listener_name = "tcp_" + std::to_string(socket_fd) + "_" + std::to_string(listener_id);
        listener_id++;
        state_listeners_[socket_fd] = func;
        minfo("tcp sender attach listener, socket[%d], total count %d", socket_fd, state_listeners_.size());
        notifyConnectionState();
        return listener_name;
    }

    void attachConnectionListener(std::function<void(bool)> func){ connection_notify = func;}
    /**
     * @brief 删除监听者
     *
     * @param socket_fd
     */
    void popListener(int socket_fd)
    {
        if (state_listeners_.find(socket_fd) != state_listeners_.end())
        {
            state_listeners_.erase(socket_fd);
            minfo("pop robot state listener %d", socket_fd);
        }

        minfo("socket[%d]quit, remain listener count %d", socket_fd, state_listeners_.size());
        notifyConnectionState();
    }
    /**
     * @brief 接收即将退出的监听者
     *
     * @param socket_fd
     */
    void popListenerLater(int socket_fd)
    {
        mlog_mutex::LogMutexUtil lock(&state_lock_);
        listeners_to_pop_.push_back(socket_fd);
    }
    /**
     * @brief 缓存发送消息
     *
     * @param msg
     * @return int
     */
    int sendMsgs(const std::string &msg)
    {
        if(state_listeners_.empty()){
            return 0;
        }
        mlog_mutex::LogMutexUtil lock(&data_mutex_);
        send_msgs_deuqe_.push_back(msg);
        return 1;
    }
    /**
     * @brief 线程调度函数， 存在监听者时，回调tcp发送函数
     *
     */
    void threadFunc()
    {
        minfo("sender thread on...");
        while (!quit_)
        {
            usleep(1000);
            state_lock_.lock();
            if (listeners_to_pop_.size() > 0)
            {
                for (auto p_l : listeners_to_pop_)
                {
                    popListener(p_l);
                }
                listeners_to_pop_.clear();
            }
            if (!send_msgs_deuqe_.empty())
            {
                static int cnts = 0;
                cnts++;
                data_mutex_.lock();
                std::string response_str = send_msgs_deuqe_[0];
                send_msgs_deuqe_.pop_front();
                data_mutex_.unlock();
                for (auto l : state_listeners_)
                {
                    l.second(l.first, response_str);
                    // minfo("%s", state_str.c_str());
                }
            }

            state_lock_.unlock();
        }
        minfo("seneder quit...");
    }
};
#define tcp_sender_global TcpServerBroadcaster::getInstance()