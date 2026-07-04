#pragma once
#include <deque>
#include <mutex>

#include "carm_utilities/logger.h"
#include "net_server/base_session.h"
#include "net_server/http_response.h"
#include "net_server/net_server.h"

namespace carm {
namespace net {
template <typename DerivedT>
class WebSocketSession : public BaseSession {
public:
    WebSocketSession(NetServerPtr server) : BaseSession(server) {}

    ~WebSocketSession() override { LOG(INFO) << "WebSocketSession destructor"; }

    bool Send(std::string&& message) override {
        auto& ws = Derived().WS();
        if (ws.is_open()) {
            NetErrorCode ec;
            {
                std::lock_guard<std::mutex> lock(write_mutex_);
                ws.write(net::buffer(message), ec);
            }
            if (ec) {
                LOG(ERROR) << "WebSocket send error: " << ec.message();
                return false;
            }
            return true;
        }
        LOG(ERROR) << "WebSocket is not open, cannot send message.";
        return false;
    }

    bool SendAsync(std::string&& message) override {
        if (Derived().WS().is_open()) {
            DoWrite(std::move(message));
            return true;
        }
        return false;
    }

    void Run(HttpRequest req) {
        Derived().WS().set_option(
                websocket::stream_base::timeout::suggested(beast::role_type::server));
        Derived().WS().set_option(
                websocket::stream_base::decorator([](websocket::response_type& res) {
                    res.set(HttpField::server, "License-Server/1.0");
                }));

        Derived().WS().async_accept(req, [self = Derived().shared_from_this()](NetErrorCode ec) {
            self->OnAccept(ec);
        });
    }

    void Run() override {
        LOG(INFO) << "WebSocket session is running";
        Derived().WS().set_option(
                websocket::stream_base::timeout::suggested(beast::role_type::server));
        Derived().WS().async_accept(
                [self = Derived().shared_from_this()](NetErrorCode ec) { self->OnAccept(ec); });
    }

private:
    DerivedT& Derived() { return static_cast<DerivedT&>(*this); }

    void DoWrite(std::string&& message) override {
        std::lock_guard<std::mutex> lock(write_mutex_);
        write_queue_.emplace_back(std::move(message));
        auto size = write_queue_.size();
        if (size > 100) {
            LOG(WARNING) << "Session ID: " << session_id_
                         << ", Write queue size exceeded limit: " << size;
        }

        if (size == 1)  // 如果是第一个消息，开始写入
        {
            DoWriteOne(std::move(write_queue_.front()));
        }
    }

    void DoWriteOne(std::string&& message) {
        Derived().WS().async_write(
                net::buffer(std::move(message)),
                beast::bind_front_handler(
                        &WebSocketSession::OnWrite, Derived().shared_from_this(), true));
    }

    void DoRead() override {
        buffer_.consume(buffer_.size());  // clear buffer
        Derived().WS().async_read(
                buffer_,
                beast::bind_front_handler(&WebSocketSession::OnRead, Derived().shared_from_this()));
    }

    void DoClose() override {
        // 会话列表移除
        {
            std::lock_guard<std::mutex> lock(server_->sessions_mutex_);
            server_->sessions_list_.erase(session_id_);
        }
        // 清空写队列
        {
            std::lock_guard<std::mutex> lock(write_mutex_);
            LOG(WARNING) << "Closing WebSocket session: " << session_id_
                         << ", remaining messages in queue: " << write_queue_.size();
            write_queue_.clear();
        }
        session_id_.clear();
        if (!Derived().WS().is_open()) {
            LOG(WARNING) << "WebSocket is already closed";
            return;
        }
        Derived().WS().async_close(NetWsCloseCode::normal, [](NetErrorCode ec) {
            if (ec) {
                LOG(ERROR) << "WebSocket close error: " << ec.message();
            } else {
                LOG(INFO) << "WebSocket connection closed gracefully";
            }
        });
    }

    void OnAccept(NetErrorCode ec) {
        if (ec) {
            LOG(ERROR) << "WebSocket accept error: " << ec.message();
            return;
        }

        LOG(INFO) << "WebSocket connection established";

        // 生成会话ID
        session_id_ = std::to_string(reinterpret_cast<uintptr_t>(this));
        LOG(INFO) << "Create new WebSocket, session ID: " << session_id_;

        // 注册到会话管理器
        {
            std::lock_guard<std::mutex> lock(server_->sessions_mutex_);
            server_->sessions_list_[session_id_] = Derived().shared_from_this();
        }

        DoRead();
    }

    void OnRead(NetErrorCode ec, std::size_t bytes_transferred) override {
        if (ec) {
            LOG(ERROR) << "WebSocket read error: " << ec.message();
            DoClose();
            return;
        }

        // parse the message as HTTP like request
        HttpRequestParser parser;
        parser.eager(true);
        parser.put(buffer_.data(), ec);
        if (ec) {
            LOG(ERROR) << "Failed to parse HTTP request from WebSocket buffer: " << ec.message();
            DoClose();
            return;
        }
        // convert to the base class request, and assign
        static_cast<HttpRequestRaw&>(request_) = parser.get();
        HandleRequest();
        DoRead();  // 继续读取下一条消息
    }

    void OnWrite(bool keep_alive, NetErrorCode ec, std::size_t bytes_transferred) override {
        if (ec) {
            LOG(ERROR) << "WebSocket write error: " << ec.message();
            DoClose();
            return;
        }

        std::lock_guard<std::mutex> lock(write_mutex_);
        write_queue_.pop_front();
        if (!write_queue_.empty()) {
            DoWriteOne(std::move(write_queue_.front()));
        }
    }

    void SendResponse(HttpResponse&& response) override {
        BaseSession::DoWrite(std::move(response));
    }

    std::deque<std::string> write_queue_;  // 用于存储待发送的消息
    std::mutex write_mutex_;               // 用于保护写队列的互斥锁
};

class WebsocketSessionPlain : public WebSocketSession<WebsocketSessionPlain>,
                              public std::enable_shared_from_this<WebsocketSessionPlain> {
    NetWsStream ws_;

public:
    // Create the session
    WebsocketSessionPlain(NetTcpStream&& stream, NetServerPtr server)
            : WebSocketSession(server), ws_(std::move(stream)) {
        beast::get_lowest_layer(ws_).expires_never();
    }
    WebsocketSessionPlain(NetSocket&& socket, NetServerPtr server)
            : WebSocketSession(server), ws_(NetTcpStream(std::move(socket))) {}

    // Called by the base class
    NetWsStream& WS() { return ws_; }
};

class WebsocketSessionSSL : public WebSocketSession<WebsocketSessionSSL>,
                            public std::enable_shared_from_this<WebsocketSessionSSL> {
    NetWsSSLStream wss_;

public:
    // Create the WebsocketSessionSSL
    WebsocketSessionSSL(NetSSLStream&& stream, NetServerPtr server)
            : WebSocketSession(server), wss_(std::move(stream)) {
        beast::get_lowest_layer(wss_).expires_never();
    }

    // Called by the base class
    NetWsSSLStream& WS() { return wss_; }
};

DEFINE_SMART_PTR(WebsocketSessionPlain)
DEFINE_SMART_PTR(WebsocketSessionSSL)

WebsocketSessionPlainPtr make_websocket_session(NetTcpStream stream, NetServerPtr server) {
    return std::make_shared<WebsocketSessionPlain>(std::move(stream), server);
}

WebsocketSessionSSLPtr make_websocket_session(NetSSLStream stream, NetServerPtr server) {
    return std::make_shared<WebsocketSessionSSL>(std::move(stream), server);
}
}  // namespace net
}  // namespace carm