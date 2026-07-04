#pragma once

#include "tcp_server.h"
#include <jsoncpp/json/json.h>

#include <condition_variable>
#include <mutex>

namespace carm{
using TcpRequestHanldeFunc = std::function<Json::Value(const Json::Value &)>;
using TcpRequestHanldeMap = std::map<std::string, std::function<Json::Value(const Json::Value &)>>;

using TcpRequestHanldeFunc2 = std::function<int(const std::string &, std::string &)>;
using TcpRequestHanldeMap2 = std::map<std::string, std::function<int(const std::string &, std::string &)>>;

class TcpServerWrapper : public iRecieveListener{
private:
    TcpRequestHanldeMap request_handle;
    TcpRequestHanldeMap2 request_handle2;

    int handle_map_mode = 0;

    int broadcast_rate = 20;
    std::function<Json::Value(void)> broadcast_func;

    std::shared_ptr<TcpServer> tcp_server = nullptr;

    std::thread broadcast_thread;

    std::mutex broadcast_mutex;
    std::condition_variable broadcast_cv;
    bool has_connection = false;

    bool tcp_close = false;
public:
    TcpServerWrapper(int port = -1);
    ~TcpServerWrapper();

    void init(int port);

    void quit();

    void registerBroadcastFunc(std::function<Json::Value(void)> func, int rate_ms = 20);
    void setBroadcastRate(int rate_ms);

    void tcpConnectionNotify(bool flag);

    virtual void onReceive(const std::string &recv_str) override;
    /**
     * @brief 设置tcp请求处理函数，不可同时设置两种类型的handle map
     * 
     * @param map 
     */
    void setHandleMap(TcpRequestHanldeMap &map);
    void setHandleMap(TcpRequestHanldeMap2 &map);

    int sendMsgs(const std::string &msg);
private:
    std::string commandHandle(const std::string &cmd_str);
    void broadcastAutomaticThreadFunc();
};
}



