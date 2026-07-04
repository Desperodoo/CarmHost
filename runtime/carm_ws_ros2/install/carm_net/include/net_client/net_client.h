#pragma once

#include "net_client/base_client.h"
#include "net_server/common.h"

namespace carm {
namespace net {
class NetClient {
public:
    NetClient(NetClientConfigPtr config, BaseClientPtr client);
    virtual ~NetClient();

    int Connect();
    int Disconnect();
    bool IsConnected() const;

    // send http like request, no matter the protocol, http or websocket or tcp
    NetClientResult Send(const std::string& url, const std::string& data);
    bool SendAsync(const std::string& url, const std::string& data, MessageCallback callback);

    // send data directly to the server, the url is /
    NetClientResult Send(const std::string& data);
    bool SendAsync(const std::string& data, MessageCallback callback);

    BaseClientPtr GetClient() { return client_; }

    bool IsRunning() const { return running_; }

    // set event handlers
    void SetConnectionCallback(ConnectionCallback callback);
    void SetErrorCallback(ErrorCallback callback);
    void SetMessageHandler(MessageCallback handler);  // 接收服务端广播消息

private:
    BaseClientPtr client_ = nullptr;
    NetIOContextPtr ioc_ = nullptr;
    NetClientConfigPtr config_ = nullptr;
    bool running_{false};
    std::thread workerThread_;
};

DEFINE_SMART_PTR(NetClient)

}  // namespace net
}  // namespace carm