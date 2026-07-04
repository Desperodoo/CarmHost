#pragma once

#include <string>
namespace carm{
class BasicClientInterface
{
public:
    std::string end_signature = "";
    bool print_ = true;
public:
    BasicClientInterface(const std::string& signature = "") : end_signature(signature){}
    
    virtual ~BasicClientInterface(){}
    virtual int connectServer(double timeout1) = 0;
    virtual void sendMsg(const std::string &request_str) = 0;
    virtual void sendMsg(const char* request_str, int size){}
    virtual void closeClient() = 0;
    virtual std::string recieveMsg() = 0;
    virtual int recieveMsg(char* data, int size){return 0;}
    void setPrintFlag(bool flag){print_ = flag;}
};
}

