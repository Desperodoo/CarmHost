#pragma once

#include <jsoncpp/json/json.h>

#include <functional>
#include <mutex>
#include <thread>
#include <vector>

#include "carm_utilities/data_queue.hpp"
#include "carm_utilities/thread_util.hpp"
#include "client_basic_interface.hpp"
#include "log_time.h"
#include "user_interface.h"
namespace carm {
class CommunicationClient : public ThreadUnit {
public:
    CommunicationClient();
    ~CommunicationClient();

    void setPrintFlag(bool flag);

    void setClientHandle(std::shared_ptr<BasicClientInterface> handle);
    std::shared_ptr<BasicClientInterface> getClientHandle() { return com_handle; }
    void attachListener(iRecieveListener* listener);
    void releaseListener(iRecieveListener* listener);
    void registerConnectChangedCallback(std::function<void(bool)> callback) {
        connect_changed_callback_ = callback;
    }
    void releaseConnectChangedCallback() { connect_changed_callback_ = nullptr; }

    void registerMsgListener(std::function<void(const std::string&)> func);
    /**
     * @brief 设置是否需要检测心跳，websocket 可开启
     *
     * @param flag
     */
    void setHeartbeatMonitor(bool flag) { monitor_heartbeat = flag; };
    void setHeartbeatTimeout(double ms) { heartbeat_timeout = ms; }
    void setHeartbeatMsg(const std::string& msg) { heartbeat_str = msg; }

    virtual void threadCycle() override;

    int connect(const std::string& ip, int port, double timeout = 1);
    void disConnect();
    bool isConnected();
    int sendMsg(const std::string& send_msg);
    int sendMsg(const char* data, int size);
    int sendRequest(const Json::Value& send_json);

    void setSendRate(double rate_ms);
    void setRecvRate(double rate_ms);

    void setSendMode(bool ansync);
    void setBroadcastMode(bool flag);

public:
    /**
     * @brief 超过该设置的频率未收到数据则打印
     *
     * @param rate_ms
     */
    void setMonitorRecvRate(double rate_ms) { monitor_recv_rate = rate_ms; }

private:
    void broadcastDataFunc();
    void sendHeartbeatFunc();
    void sendRequestFunc();

    void releaseListener() {
        std::lock_guard<std::mutex> lock(data_listener_mutex_);
        data_listeners.clear();
    }

private:
    std::shared_ptr<BasicClientInterface> com_handle = nullptr;
    double send_rate = 0.5;
    double recv_rate = 0.5;

    bool is_connected = false;
    bool monitor_heartbeat = true;
    double heartbeat_timeout = 3000;
    std::vector<iRecieveListener*> data_listeners;
    std::vector<std::function<void(const std::string&)>> protocol_listener_;
    std::mutex data_listener_mutex_;
    std::thread broadcast_func;
    std::thread send_heartbeat_func;
    std::thread send_request_func;
    std::mutex send_mutex_;
    std::vector<std::string> send_queue;
    std::mutex recv_mutex_;
    std::vector<std::string> recv_queue;

    std::string recv_str_cache = "";
    std::string heartbeat_str = "";

    log_time::TimerUnit recv_timer;
    log_time::TimerUnit send_timer;
    int timeout_cnt = 1;
    double monitor_recv_rate = 1000;

    std::mutex disconnect_mutex_;

    bool send_ansync_ = true;
    bool broadcast_mode_ = true;

    bool print_ = true;

    bool no_data_ = false;

    std::function<void(bool)> connect_changed_callback_ = nullptr;
};
}  // namespace carm
