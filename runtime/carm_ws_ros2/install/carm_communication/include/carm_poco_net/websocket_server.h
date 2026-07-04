/**
 * @file websocket_handle.h
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2021-09-15
 *
 * @copyright Copyright (c) 2021
 *
 */

#pragma once
#include "Poco/Buffer.h"
#include "Poco/Net/HTTPRequestHandler.h"
#include "Poco/Net/HTTPRequestHandlerFactory.h"
#include "Poco/Net/HTTPServer.h"
#include "Poco/Net/HTTPServerParams.h"
#include "Poco/Net/HTTPServerRequest.h"
#include "Poco/Net/HTTPServerResponse.h"
#include "Poco/Net/NetException.h"
#include "Poco/Net/ServerSocket.h"
#include "Poco/Net/SocketStream.h"
#include "Poco/Net/WebSocket.h"
#include "Poco/Thread.h"
#include "Poco/Util/ServerApplication.h"

#include "log_manager.h"
#include "log_time.h"
#include "log_mutex.h"

#include <functional>
#include <map>
#include <memory>
#include <condition_variable>
#include <mutex>

#include "cross_platform_def.h"

#include "server_basic_interface.hpp"
#include "carm_utilities/data_queue.hpp"
namespace carm
{
    using Poco::Net::HTTPRequest;
    using Poco::Net::HTTPResponse;
    using Poco::Net::HTTPServerRequest;
    using Poco::Net::HTTPServerResponse;
    using Poco::Net::SocketStream;
    using Poco::Net::WebSocket;
    using Poco::Net::WebSocketException;

    class WebSocketHandler : public Poco::Net::HTTPRequestHandler
    {
    public:
        WebSocketHandler(int uid) { unique_id_ = uid; };
        ~WebSocketHandler(){};

        virtual void handleRequest(HTTPServerRequest &request, HTTPServerResponse &response) override;

        void registerMsgListener(std::function<void(const std::string &)> func) { msg_listener_ = func; };
        void registerQuitListener(std::function<void(int)> func) { handle_quit_listener_ = func; };

        void sendMsg(const std::string &msg);

        void terminateServer();

        void setRecvRate(double rate_ms){
            // minfo("%Cset recv rate %d ms", 200, rate_ms);
            recv_rate_ = rate_ms;
        }
    private:
        std::shared_ptr<WebSocket> websocket_;
        int unique_id_ = -1;
        bool communication_stop_ = false;

        std::function<void(const std::string &)> msg_listener_ = nullptr;
        std::function<void(int)> handle_quit_listener_ = nullptr;

        std::string last_err = "";
        double recv_rate_ = 0.5;
    };

    class WebSocketHandlerFactory : public Poco::Net::HTTPRequestHandlerFactory
    {
    public:
        WebSocketHandlerFactory(int port)
        {
            minfo("WebSocketHandlerFactory construct...");
            port_ = port;
        }
        ~WebSocketHandlerFactory()
        {
            // minfo("WebSocketHandlerFactory destruct");
        }
        void terminateServer(){
            exit_flag = true;
            mlog_mutex::LogMutexUtil lock(&handle_mutex_);
            for (auto &handle : ws_handle_map_)
            {
                if (handle.second)
                    handle.second->terminateServer();
            }
            ws_handle_map_.clear();
        }
        void setExitFlag(bool flag){ exit_flag = flag;}
        void registerMsgListener(std::function<void(const std::string &)> func) { msg_listener_ = func; };
        void registerConnectionListener(std::function<void(bool)> func) { connection_listener_ = func; };

        void popSocketHandle(int uid)
        {
            mlog_mutex::LogMutexUtil lock(&handle_mutex_);
            if (ws_handle_map_.find(uid) != ws_handle_map_.end())
            {
                ws_handle_map_.erase(uid);
                minfo("websocket %d quit, remain connection counts %d", uid, ws_handle_map_.size());
            }
            if (ws_handle_map_.empty())
            {
                connection_listener_(false);
            }
        }
        Poco::Net::HTTPRequestHandler *createRequestHandler(const HTTPServerRequest &request)
        {
            (void)request;
            if(!exit_flag){
                unique_id_++;
                WebSocketHandler *ws_handle = new WebSocketHandler(unique_id_);
                ws_handle->setRecvRate(recv_rate_);
                if (msg_listener_)
                {
                    ws_handle->registerMsgListener(msg_listener_);
                }
                ws_handle->registerQuitListener(std::bind(&WebSocketHandlerFactory::popSocketHandle, this, std::placeholders::_1));
                connection_listener_(true);
                minfo("notify done");
                mlog_mutex::LogMutexUtil lock(&handle_mutex_);
                ws_handle_map_[unique_id_] = ws_handle;
                minfo("create websocket handle, id %d, current connetion counts %d", unique_id_, ws_handle_map_.size());
                return ws_handle;
            }
            else{
                minfo("exit return nullptr");
                return nullptr;
            }
        }

        void sendMsg(const std::string &msg)
        {
            mlog_mutex::LogMutexUtil lock(&handle_mutex_);
            for (auto &handle : ws_handle_map_)
            {
                if (handle.second)
                    handle.second->sendMsg(msg);
            }
        }
        void setRecvRate(int rate_ms){
            mlog_mutex::LogMutexUtil lock(&handle_mutex_);
            recv_rate_ = rate_ms;
            for (auto &handle : ws_handle_map_)
            {
                if (handle.second){
                    // minfo("%Cset recv rate %d ms", 200, rate_ms);
                    handle.second->setRecvRate(rate_ms);
                }
            }
        }

    private:
        bool exit_flag = false;
        int unique_id_ = 0;
        int port_;
        double recv_rate_ = 0.5;
        mlog_mutex::LogMutex handle_mutex_;
        std::map<int, WebSocketHandler *> ws_handle_map_;

        std::function<void(const std::string &)> msg_listener_ = nullptr;
        std::function<void(bool)> connection_listener_ = nullptr;
    };

    class WebsocketServer : public Poco::Util::ServerApplication, public BasicServerInterface
    {
    public:
        WebsocketServer(int port);
        ~WebsocketServer();

        virtual int initialize(int port = -1) override;

        virtual void terminateServer() override;

        virtual bool releaseAble() override;

        virtual void registerConnectionListener(std::function<void(bool)> func) override;
        virtual void registerMsgListener(std::function<void(const std::string &)> func) override;

        virtual void sendMsg(const std::string &msg) override;

        virtual void setRecvRate(double rate_ms) override;

        void recieveMsgCallback(const std::string &msg);
        void connectionNotify(bool flag);
    protected:
        void uninitialize();
    private:
        void waitForConnectionThreadFunc(int port);
        void sendMsgThreadFunc();
        void recieveMsgThreadFunc();

    private:
        int connection_counts_ = 0;
        bool connection_stop_ = false;

        WebSocketHandlerFactory* ws_fc_ = nullptr;
        std::shared_ptr<Poco::Net::ServerSocket> server_socket_;
        std::shared_ptr<Poco::Net::HTTPServer > http_server_;

        // DataQueue<std::string> send_queue_;
        // DataQueue<std::string> recv_queue_;
        std::vector<std::string> send_queue_;
        std::vector<std::string> recv_queue_;
        std::mutex recv_data_mutex_;
        std::mutex send_data_mutex_;

        std::function<void(bool)> connection_listener_ = nullptr;
        std::function<void(const std::string &)> msg_listener_ = nullptr;

        std::thread wait_connection_thread_;
        std::thread send_thread_;
        std::thread broadcast_thread_;

        bool wait_connection_thread_quit_ = false;
        bool send_thread_quit_ = false;
        bool broadcast_thread_quit_ = false;

        bool has_connection_ = false;
        std::mutex recv_mutex_;
        std::mutex send_mutex_;
        std::condition_variable connection_cv;
    };
}
