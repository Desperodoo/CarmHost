
#pragma once
#include <functional>
#include <thread>

#include "carm_utilities/optional.hpp"
#include "net_server/common.h"

// todo change namespace
namespace carm {
namespace net {
// SDK配置
struct NetClientConfig {
    std::string serverHost = "localhost";
    int serverPort = 8080;
    bool useSSL = false;
    int connectionTimeout = 1000;  // 毫秒
    int heartbeatInterval = 3000;  // 毫秒
    std::string processId;
    std::string feature = "main";
    bool autoReconnect = true;
    int reconnectInterval = 3000;  // 毫秒
    int maxReconnectAttempts = 5;
};
DEFINE_SMART_PTR(NetClientConfig)

enum class NetClientErrorCode : int {
    SUCCESS = 0,
    UNKNOWN_HOST,       // 未知主机, 可能是域名解析失败
    CONNECTION_FAILED,  // 连接失败, 可能是网络问题或服务器不可达
    CONNECTION_CLOSED,  // 连接已关闭, 可能是服务器主动断开连接
    WRITE_ERROR,        // 消息发送失败, 可能是网络问题或连接已关闭
    READ_ERROR,         // 消息接收失败, 可能是网络问题或连接已关闭
    UNKNOWN_ERROR,      // 未知错误, 可能是其他异常情况
    TIMEOUT,            // 等待超时, 可能是请求未在指定时间内完成

    NETWORK_ERROR,
    SSL_ERROR,
    HANDSHAKE_ERROR,
    MESSAGE_PARSE_ERROR,
    RECONNECT_FAILED,
    INVALID_RESPONSE,
    AUTHENTICATION_FAILED,
    PERMISSION_DENIED,
    FEATURE_NOT_SUPPORTED,
    SERVER_ERROR,
};

template <typename T>
using NetResult = carm::Optional<T, NetClientErrorCode, NetClientErrorCode::SUCCESS>;
using NetClientResult = NetResult<std::string>;

// 回调类型定义
using ErrorCallback = std::function<void(const NetClientResult&)>;
using MessageCallback = std::function<void(const NetClientResult&)>;
using ConnectionCallback = std::function<void(bool)>;

class BaseClient : public std::enable_shared_from_this<BaseClient> {
public:
    BaseClient(NetClientConfigPtr config) : config_(config) {}
    virtual ~BaseClient() = default;

    virtual bool Connect() = 0;
    virtual void Disconnect() = 0;
    virtual bool IsConnected() const = 0;

    // send http like request, no matter the protocol, http or websocket or tcp
    virtual NetClientResult Send(const std::string& url,
                                 const std::string& data,
                                 const std::chrono::milliseconds& timeout) = 0;
    virtual NetClientResult Send(const std::string& url, const std::string& data) = 0;
    virtual bool SendAsync(const std::string& url,
                           const std::string& data,
                           MessageCallback callback) = 0;

    // send data directly to the server, the url is /
    virtual NetClientResult Send(const std::string& data,
                                 const std::chrono::milliseconds& timeout) = 0;
    virtual NetClientResult Send(const std::string& data) = 0;
    virtual bool SendAsync(const std::string& data, MessageCallback callback) = 0;

private:
    friend class NetClient;
    void SetConnectionCallback(ConnectionCallback callback) {
        connectionCallback_ = std::move(callback);
    }
    void SetErrorCallback(ErrorCallback callback) { errorCallback_ = std::move(callback); }
    void SetMessageHandler(MessageCallback handler) { messageHandler_ = std::move(handler); }
    void SetIOContext(NetIOContextPtr ioc) { ioc_ = std::move(ioc); }

protected:
    NetClientConfigPtr config_;
    NetIOContextPtr ioc_;

    // 回调函数
    ErrorCallback errorCallback_;            // 用于处理错误
    MessageCallback messageHandler_;         // 用于处理接收到的消息
    ConnectionCallback connectionCallback_;  // 用于处理连接状态变化
};

DEFINE_SMART_PTR(BaseClient)
}  // namespace net

}  // namespace carm