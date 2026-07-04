#pragma once

#include "server_basic_interface.hpp"
#include "carm_utilities/data_queue.hpp"

#include <thread>
#include <string>
#include <map>
#include <functional>
#include <condition_variable>
#include <mutex>

namespace carm
{
    class TcpServerHandler{
    public:
        TcpServerHandler(int socket_id, int uid, int rate_ms);
        ~TcpServerHandler();

        void sendMsg(const std::string &msg);

        void terminate();

        void registerMsgListener(std::function<void(const std::string &)> func) { msg_listener_ = func; };
        void registerQuitListener(std::function<void(int)> func) { handle_quit_listener_ = func; };

        int getSocketId(){return socket_id_;}
        int getUniqueId(){return unique_id_;}

        void setEndSignature(const std::string& signature){end_signature = signature;}
    private:
        void recieveThreadFunc(int rate_ms);
    private:
        bool quit_ = false;
        int socket_id_ = -1;
        int unique_id_ = -1;

        std::string recv_str = "";

        std::function<void(const std::string &)> msg_listener_ = nullptr;
        std::function<void(int)> handle_quit_listener_ = nullptr;

        std::thread recieve_thread_;
        std::string end_signature = "";

        int tcp_cnts = 0;
    };
    class CarmTcpServer : public BasicServerInterface
    {
    public:
        CarmTcpServer();
        ~CarmTcpServer();
        
        virtual int initialize(int port = -1) override;

        virtual void terminateServer() override;

        virtual bool releaseAble() override;

        virtual void registerConnectionListener(std::function<void(bool)> func) override;
        virtual void registerMsgListener(std::function<void(const std::string &)> func) override;

        virtual void sendMsg(const std::string &msg) override;
    public:
        void recieveMsgCallback(const std::string &msg);
        void popSocketHandle(int uid);
        void connectionNotify(bool flag);
    private:
        void creatSocketHandle(int socket_);

        void waitForConnectionThreadFunc(int port);
        void sendMsgThreadFunc();
        void recieveMsgThreadFunc(int port);
        void minitorThread();
    private:
        int uniuqe_id_generator_ = 0;
        int base_socket_ = -1;
        std::map<int, std::shared_ptr<TcpServerHandler>> alive_sockets_;
        std::vector<int> pop_list_;
        std::mutex handle_mutex_;
        std::condition_variable cv_;

        int connection_counts_ = 0;
        bool connection_stop_ = false;

        DataQueue<std::string> send_queue_;
        DataQueue<std::string> recv_queue_;

        std::function<void(bool)> connection_listener_ = nullptr;
        std::function<void(const std::string &)> msg_listener_ = nullptr;

        std::thread wait_connection_thread_;
        std::thread send_thread_;
        std::thread broadcast_thread_;
        std::thread monitor_thread_;

        bool wait_connection_thread_quit_ = false;
        bool send_thread_quit_ = false;
        bool broadcast_thread_quit_ = false;

        bool has_connection_ = false;
        std::mutex recv_mutex_;
        std::mutex send_mutex_;
        std::condition_variable connection_cv;
    };
}