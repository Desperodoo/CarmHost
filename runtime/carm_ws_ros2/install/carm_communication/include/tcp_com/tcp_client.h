#pragma once

#include <string>
#include <stdio.h>
#include <deque>

#include "client_basic_interface.hpp"

#define RECIEVE_MAX_SIZE 1024*1024*2
#define SEND_MAX_SIZE 1024

#define TCP_ERROR       -1
#define TCP_TIMEOUT     0

typedef uint8_t byte;

typedef int tcp_socket_fd;

namespace carm{
class TcpClient : public BasicClientInterface{
public:
    TcpClient(const std::string& ip, int port);
    ~TcpClient();

    virtual int connectServer(double timeout) override;
    virtual void sendMsg(const std::string &request_str) override;
    virtual void sendMsg(const char* request_str, int size) override;
    virtual void closeClient() override;
    virtual std::string recieveMsg() override;
    virtual int recieveMsg(char* data, int size);
private:
    std::string ip_ = "";
    int port_;
    tcp_socket_fd socket_fd_ = -1;
    std::deque<std::string> recv_deque;
    std::string recv_str_cache = "";
};
}
