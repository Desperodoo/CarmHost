#ifndef WEBSOCKETCLIENT_H
#define WEBSOCKETCLIENT_H

#include "Poco/Net/Net.h"
#include "Poco/Net/WebSocket.h"
#include "Poco/Net/SocketStream.h"
#include "Poco/Net/HTTPClientSession.h"
#include "Poco/Net/HTTPServer.h"
#include "Poco/Net/HTTPServerParams.h"
#include "Poco/Net/HTTPRequestHandler.h"
#include "Poco/Net/HTTPRequestHandlerFactory.h"
#include "Poco/Net/HTTPServerRequest.h"
#include "Poco/Net/HTTPServerResponse.h"
#include "Poco/Net/ServerSocket.h"
#include "Poco/Net/NetException.h"
#include "Poco/Thread.h"
#include "Poco/Buffer.h"

#include <memory>

#include "client_basic_interface.hpp"

#include "log_time.h"

using Poco::Net::HTTPClientSession;
using Poco::Net::HTTPRequest;
using Poco::Net::HTTPResponse;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;
using Poco::Net::SocketStream;
using Poco::Net::WebSocket;
using Poco::Net::WebSocketException;

namespace carm{
class WebSocketClient : public BasicClientInterface
{
public:
   explicit WebSocketClient(const std::string ip, const uint16_t port);
    ~WebSocketClient();
    virtual int connectServer(double timeout) override;
    virtual void sendMsg(const std::string &request_str) override;
    virtual void closeClient() override;
    virtual std::string recieveMsg() override;
private:
    HTTPClientSession cs;
    HTTPRequest request;
    HTTPResponse response;
    std::shared_ptr<WebSocket> ws;
    Poco::Timespan spc; //超时变量

    char* recv_buf = NULL;

    log_time::TimerUnit recv_timer;
    log_time::TimerUnit recv_timer1;
};
}

#endif // WEBSOCKETCLIENT_H
