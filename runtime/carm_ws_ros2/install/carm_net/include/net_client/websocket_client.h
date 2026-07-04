#pragma once

#include <jsoncpp/json/json.h>

#include <atomic>
#include <condition_variable>
#include <deque>
#include <thread>
#include <unordered_map>

#include "net_client/base_client.h"
#include "net_server/common.h"

namespace carm {
namespace net {
// CRTP(奇异递归模板模式) pattern to allow derived classes to access WS() method
template <typename DerivedT>
class WebSocketClient : public BaseClient {
public:
    // WebSocket连接状态
    enum State { DISCONNECTED, CONNECTING, CONNECTED };

    // websocket
    WebSocketClient(NetClientConfigPtr config);
    virtual ~WebSocketClient() = default;

    State GetState() const;

    // 连接方法
    virtual bool Connect() override;
    virtual void Disconnect() override;
    virtual bool IsConnected() const override;

    virtual NetClientResult Send(const std::string& url,
                                 const std::string& data,
                                 const std::chrono::milliseconds& timeout) override;
    virtual NetClientResult Send(const std::string& url, const std::string& data) override;
    virtual bool SendAsync(const std::string& url,
                           const std::string& data,
                           MessageCallback callback) override;

    virtual NetClientResult Send(const std::string& data,
                                 const std::chrono::milliseconds& timeout) override;
    virtual NetClientResult Send(const std::string& data) override;
    virtual bool SendAsync(const std::string& data, MessageCallback callback) override;

private:
    DerivedT& Derived() { return static_cast<DerivedT&>(*this); }
    const DerivedT& Derived() const { return static_cast<const DerivedT&>(*this); }

    // 内部连接方法
    bool DoConnect();
    void DoRead();
    void DoWrite(const std::string& message);
    void DoWriteNext();
    void DoClose();

    // 处理连接事件
    void OnRead(NetErrorCode ec, std::size_t bytes_transferred);
    void OnWrite(NetErrorCode ec, std::size_t bytes_transferred);
    void OnClose(NetErrorCode ec);

    // 处理重连
    void ScheduleReconnect();
    // 同步发送等待响应消息
    NetClientResult WaitForResponse(const std::string& requestId,
                                    const std::chrono::milliseconds& timeout);
    void ParseHttpResponse(const std::string& message);

protected:
    // 内部数据
    NetIOContextStrandPtr strand_ = nullptr;
    NetFlatBuffer buffer_;
    std::atomic<State> state_ = State::DISCONNECTED;
    int reconnectAttempts_ = 0;
    std::atomic_bool closing_ = false;

    // 异步回调处理
    std::mutex callbackMutex_;
    std::unordered_map<std::string, MessageCallback> pendingCallbacks_;

    // 响应处理
    std::mutex responseMutex_;
    std::condition_variable responseCondition_;
    std::unordered_map<std::string, std::string> pendingResponses_;

    // 写入队列，用于管理待发送的消息
    std::mutex sendMutex_;
    std::deque<std::string> writeQueue_;
};

class WebSocketClientPlain : public WebSocketClient<WebSocketClientPlain> {
private:
    NetWsStreamPtr ws_ = nullptr;

public:
    using WebSocketClient::WebSocketClient;
    virtual ~WebSocketClientPlain();

    NetWsStreamPtr WS() const {
        if (!ws_) throw std::runtime_error("");
        return ws_;
    }

    NetWsStreamPtr WS() {
        [[unlikely]] if (!ws_) {
            // 初始化 ws stream
            ws_ = std::make_shared<NetWsStream>(*ioc_);
        }
        return ws_;
    }
    bool HandShake() { return true; }
};

class WebSocketClientSSL : public WebSocketClient<WebSocketClientSSL> {
private:
    NetWsSSLStreamPtr wss_ = nullptr;
    NetSSLContextPtr ssl_context_ = nullptr;

public:
    using WebSocketClient::WebSocketClient;
    WebSocketClientSSL(NetClientConfigPtr config,
                       const std::string& cert_path,
                       const std::string& key_path,
                       const std::string& ca_path);
    virtual ~WebSocketClientSSL();

    // 初始化 ssl 上下文, 使用自定义证书
    bool InitializeSSLContext(const std::string& cert_path,
                              const std::string& key_path,
                              const std::string& ca_path);

    NetWsSSLStreamPtr WS() const {
        if (!wss_) throw std::runtime_error("");
        return wss_;
    }

    NetWsSSLStreamPtr WS() {
        [[unlikely]] if (!wss_) {
            // 初始化 wss stream
            wss_ = std::make_shared<NetWsSSLStream>(*ioc_, *ssl_context_);
        }
        return wss_;
    }

    bool HandShake();
};

DEFINE_SMART_PTR(WebSocketClientPlain)
DEFINE_SMART_PTR(WebSocketClientSSL)

}  // namespace net
}  // namespace carm
