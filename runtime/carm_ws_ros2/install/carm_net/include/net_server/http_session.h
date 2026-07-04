#pragma once
#include "carm_utilities/logger.h"
#include "net_server/base_session.h"
#include "net_server/http_request.h"
#include "net_server/http_response.h"
#include "net_server/websocket_session.h"

namespace carm {
namespace net {
template <typename DerivedT>
class HttpSession : public BaseSession {
public:
    HttpSession(NetServerPtr server) : BaseSession(server) {}
    ~HttpSession() override { LOG(INFO) << "HttpSession destructor"; }

    void Run() {
        // Set the timeout.
        beast::get_lowest_layer(Derived().Stream()).expires_after(std::chrono::seconds(30));
        DoRead();
    }

protected:
    virtual bool Send(std::string&& message) {
        throw std::runtime_error("SendAsync not implemented");
    }
    virtual bool SendAsync(std::string&& message) {
        throw std::runtime_error("SendAsync not implemented");
    }
    DerivedT& Derived() { return static_cast<DerivedT&>(*this); }
    virtual void DoRead() override {
        request_ = {};

        http::async_read(Derived().Stream(),
                         buffer_,
                         request_,
                         [self = Derived().shared_from_this()](NetErrorCode ec,
                                                               std::size_t bytes_transferred) {
                             self->OnRead(ec, bytes_transferred);
                         });
    }
    virtual void OnRead(NetErrorCode ec, std::size_t bytes_transferred) override {
        boost::ignore_unused(bytes_transferred);

        if (ec == http::error::end_of_stream) {
            return DoClose();
        }

        if (ec) {
            LOG(ERROR) << "HTTP read error: " << ec.message();
            return;
        }

        request_.DoParse();

        // 检查是否为WebSocket升级请求
        if (websocket::is_upgrade(request_)) {
            // 转换为WebSocket会话
            make_websocket_session(Derived().ReleaseStream(), server_)->Run(std::move(request_));
            return;
        }

        HandleRequest();
    }
    virtual void OnWrite(bool keep_alive, NetErrorCode ec, std::size_t bytes_transferred) override {
        boost::ignore_unused(bytes_transferred);

        if (ec) {
            LOG(ERROR) << "HTTP write error: " << ec.message();
            return;
        }

        if (!keep_alive) {
            return DoClose();
        }

        DoRead();
    }

    virtual void SendResponse(HttpResponse&& response) override {
        auto sp = std::make_shared<HttpResponse>(std::move(response));
        auto self = Derived().shared_from_this();

        http::async_write(Derived().Stream(),
                          *sp,
                          [self, sp](NetErrorCode ec, std::size_t bytes_transferred) {
                              self->OnWrite(sp->need_eof(), ec, bytes_transferred);
                          });
    }
};

// Handles a plain HTTP connection
class HttpSessionPlain : public HttpSession<HttpSessionPlain>,
                         public std::enable_shared_from_this<HttpSessionPlain> {
    NetTcpStream stream_;

public:
    // Create the session
    HttpSessionPlain(NetTcpStream&& stream, NetFlatBuffer&& buffer, NetServerPtr server)
            : HttpSession(server), stream_(std::move(stream)) {
        buffer_ = std::move(buffer);
    }

    // Called by the base class
    NetTcpStream& Stream() { return stream_; }

    // Called by the base class
    NetTcpStream&& ReleaseStream() { return std::move(stream_); }

    // Called by the base class
    void DoClose() override {
        // Send a TCP shutdown
        NetErrorCode ec;
        stream_.socket().shutdown(NetSocket::shutdown_send, ec);
    }
};

// Handles an SSL HTTP connection
class HttpSessionSSL : public HttpSession<HttpSessionSSL>,
                       public std::enable_shared_from_this<HttpSessionSSL> {
    NetSSLStream stream_;

public:
    // Create the http_session
    HttpSessionSSL(NetTcpStream&& stream,
                   NetSSLContext& ctx,
                   NetFlatBuffer&& buffer,
                   NetServerPtr server)
            : HttpSession(server), stream_(std::move(stream), ctx) {
        buffer_ = std::move(buffer);
    }

    // Start the session
    void Run() override {
        // Set the timeout.
        beast::get_lowest_layer(stream_).expires_after(std::chrono::seconds(30));

        // Perform the SSL handshake
        // Note, this is the buffered version of the handshake.
        stream_.async_handshake(ssl::stream_base::server,
                                buffer_.data(),
                                beast::bind_front_handler(&HttpSessionSSL::OnHandshake,
                                                          Derived().shared_from_this()));
    }

    // Called by the base class
    NetSSLStream& Stream() { return stream_; }

    // Called by the base class
    NetSSLStream&& ReleaseStream() { return std::move(stream_); }

    // Called by the base class
    void DoClose() override {
        // Perform the SSL shutdown
        stream_.async_shutdown(beast::bind_front_handler(&HttpSessionSSL::OnShutdown,
                                                         Derived().shared_from_this()));
    }

private:
    void OnHandshake(NetErrorCode ec, std::size_t bytes_used) {
        if (ec) {
            LOG(ERROR) << "SSL handshake error: " << ec.message();
            return DoClose();
        }
        LOG(INFO) << "SSL handshake completed successfully";
        // Consume the portion of the buffer used by the handshake
        buffer_.consume(bytes_used);

        DoRead();
    }

    void OnShutdown(NetErrorCode ec) {
        if (ec) {
            LOG(ERROR) << "SSL shutdown error: " << ec.message();
            return;
        }
        LOG(INFO) << "SSL shutdown completed successfully";
        // At this point the connection is closed gracefully
    }
};
}  // namespace net
}  // namespace carm