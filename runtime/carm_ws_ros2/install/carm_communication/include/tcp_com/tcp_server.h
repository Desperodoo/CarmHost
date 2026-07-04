#pragma once

#include <thread>
#include <string>
#include <vector>
#include <functional>

#include "user_interface.h"

typedef int tcp_socket_fd;

namespace carm{
class TcpServer{
private:
    int bind_socket;
    bool communication_stop = false;
    int connection_cnts = 0;

    std::string recv_str = "";

    std::thread connect_thread;

    std::vector<iRecieveListener*> data_listeners;
public:
    TcpServer(int port = -1);
    ~TcpServer();

    void createSocket ( int port );

    void quit();

    void attachConnectionListener(std::function<void(bool)> func);
    void attachListener(iRecieveListener* listener);

    int sendMsgs(const std::string &msg);
private:  
    void broadcastData(int socket_fd, const std::string &send_msg);
    void waitForConnection(int port);
    void tcpCommunication(tcp_socket_fd socket_fd);
};
}