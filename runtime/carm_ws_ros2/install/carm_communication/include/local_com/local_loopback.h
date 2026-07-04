#pragma once
#include <string>
#include <stdio.h>
#include <deque>
#include <functional>

#include "client_basic_interface.hpp"
#include "carm_utilities/data_queue.hpp"
#include "log_manager.h"
#include "log_time.h"
namespace carm
{
    class LocalLoopback : public BasicClientInterface
    {
    public:
        LocalLoopback(){}
        ~LocalLoopback(){}

        virtual int connectServer(double timeout){return 1;}
        virtual void closeClient(){}

        virtual void sendMsg(const std::string &request_str){
            // mwarn("%c%s, size %d", "green", request_str.c_str(), recv_queue_.size());
            if(msg_listener_){
                // minfo("%c%s", "red", request_str.c_str());
                auto resp = msg_listener_(request_str);
                recv_queue_.push_back(resp);
            }
        }
        
        virtual std::string recieveMsg(){
            if(recv_queue_.empty()){
                return "";
            }
            return recv_queue_.pop_front();
        }

    public:
        void onRecieve(const std::string& msg){
            // mwarn("%c%s", "blue", msg.c_str());
            recv_queue_.push_back(msg);
        }

        void registerMsgListener(std::function<std::string(const std::string&)> func){
            // minfo("registerMsgListener------------");
            msg_listener_ = func;
        };
    private:
        DataQueue<std::string> recv_queue_;

        std::function<std::string(const std::string&)> msg_listener_ = nullptr;
    };
}