#pragma once

#include "carm_utilities/thread_util.hpp"
#include "carm_utilities/data_queue.hpp"
#include "user_interface.h"
#include "tcp_client.h"

#include <vector> 
#include <thread>  

namespace carm{
class TcpClientWrapper: public ThreadUnit{
public:
    TcpClientWrapper();
    ~TcpClientWrapper();

    void attachListener(iRecieveListener* listener);
    virtual void threadCycle();
    void broadcastData();

    int connectSocket(const std::string& ip, int port);
    void disConnected();
    bool isConnected();
    int send (const std::string& command_id, const std::string &send_msg, double timeout_ms = 20);
private:
    void sendHeartbeatFunc();
    void sendRequestFunc();

    // std::vector<std::string> decodeMsgs(std::string & recv_msg);
private:
    std::shared_ptr<TcpClient> tcp_handle_;
    std::vector<iRecieveListener*> data_listeners_; 
    std::thread broadcast_func;
    std::thread send_heartbeat_func;
    std::thread send_request_func;
    DataQueue<std::string> send_queue;
    DataQueue<std::string> recv_queue;
    int connect_state_ = -1;

    std::string recv_str_cache = "";
};
}
