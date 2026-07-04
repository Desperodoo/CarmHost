#pragma once

#include <thread>
#include <string>
#include <functional>
#include <vector>

namespace carm{
class BasicServerInterface{
public:
    std::string end_signature = "";
    double send_rate = 0.5;
    double recieve_rate = 0.5;
public:
    virtual ~BasicServerInterface(){};

    virtual int initialize(int port = -1) = 0;

    virtual void terminateServer() = 0;

    virtual void registerConnectionListener(std::function<void(bool)> func) = 0;
    virtual void registerMsgListener(std::function<void(const std::string&)> func) = 0;

    virtual void sendMsg(const std::string &msg) = 0;

    virtual void setSendRate(double rate_ms){send_rate = rate_ms;}
    virtual void setRecvRate(double rate_ms){recieve_rate = rate_ms;}

    virtual bool releaseAble(){return true;};
};
}