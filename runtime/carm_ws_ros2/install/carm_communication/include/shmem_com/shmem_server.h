#pragma once

#include "server_basic_interface.hpp" //? for debug

#include "ivshmem_driver.h"
#include "contribute.h"
#include <string>
#include <thread>
#include <deque>
#include <mutex>
#include <functional>
namespace carm
{
    class ShmemServer : public BasicServerInterface
    {
    public:
        using MsgListenFunc = std::function<void(const std::string &)>;

    private:
        IvshmemDevContext _ctx; // 共享内存上下文
        std::thread _mng_th;
        std::mutex _send_mtx;
        std::mutex _recv_mtx;
        std::deque<std::string> _send_list; // 接受队列
        std::deque<std::string> _recv_list; // 发送队列
        MsgListenFunc _msg_lisenter;         // 数据监听
        std::function<void(bool)> _connect_listener; // 连接监听
        int _timeout = 0;
        bool _quit = false;
        bool _has_connect = false;

    public:
        /**
         * @brief Construct a new Shmem Server object
         *
         * @param start 共享内存的起始地址
         * @param size 共享内存的大小
         */
        ShmemServer();
        /**
         * @brief 使用已外部初始化共享内存的起始地址和大小初始化服务端
         *
         * @param start 共享内存的起始地址
         * @param size 共享内存的大小
         */
        ShmemServer(const char *start, uint64_t size);
        virtual ~ShmemServer();
        virtual int initialize(int port = -1) override;
        virtual void terminateServer() override;
        virtual void registerConnectionListener(std::function<void(bool)> func) override;
        virtual void registerMsgListener(MsgListenFunc func) override;

        /**
         * @brief req/rsp 模式下，发送消息给指定的 client，直接传入 string 类型的 Json 消息
         *        broadcast 模式下，在字段前加入 broadcast\r\n 前缀，表示广播消息
         *
         * @param msg
         */
        virtual void sendMsg(const std::string &msg) override;

        void *getBroadcastAreaPtr(); // 获取共享内存广播区域首地址

    private:
        void _managerThreadFunc();
        bool _read();
        bool _write();
        bool _accept();
        bool _async();
        void _clientDisconnect(bool clr_buf);
    };
} // namespace carm
