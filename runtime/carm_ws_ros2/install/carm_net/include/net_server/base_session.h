#pragma once
#include "net_server/common.h"
#include "net_server/http_request.h"

namespace carm {
namespace net {
class BaseSession {
public:
    BaseSession(NetServerPtr server);
    virtual ~BaseSession() = default;
    virtual void Run() = 0;

    //* Send a message to the client (broadcast).
    virtual bool Send(std::string&& message) = 0;
    virtual bool SendAsync(std::string&& message) = 0;

    //* utils
    static HttpResponse CreateResponse(
            HttpStatus status,
            const std::string& body,
            const std::string& content_type = "application/json",
            const std::unordered_map<std::string, std::string>& headers = {});

    std::string GetSessionId() const { return session_id_; }

protected:
    //* read/write operation
    virtual void DoWrite(std::string&& message);  // not necessary to implement in derived classes
    virtual void DoWrite(HttpResponse&& response);
    virtual void DoRead() = 0;
    virtual void DoClose() = 0;

    //* operation callback
    virtual void OnRead(NetErrorCode ec, std::size_t bytes_transferred) = 0;
    virtual void OnWrite(bool keep_alive, NetErrorCode ec, std::size_t bytes_transferred) = 0;

    //* handle request
    virtual void HandleRequest();
    virtual void SendResponse(HttpResponse&& response) = 0;

    NetFlatBuffer buffer_;
    HttpRequest request_;  // communication with HTTP like msg body
    NetServerPtr server_;
    std::string session_id_;
};
}  // namespace net
}  // namespace carm