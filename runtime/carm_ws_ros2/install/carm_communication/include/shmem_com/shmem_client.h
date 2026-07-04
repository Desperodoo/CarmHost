#pragma once
#include "client_basic_interface.hpp"
#include "ivshmem_driver.h"
#include <string>
#include <thread>
#include <deque>
#include <mutex>
#include <functional>

namespace carm
{
    class ControlArea;
    class ShmemClient : public BasicClientInterface
    {
    private:
        bool _quit = false;
        IvshmemDevContext _ctx; // 共享内存上下文
        std::thread _mng_th;
        std::mutex _send_mtx;
        std::mutex _recv_mtx;
        std::deque<std::string> _send_list; // 接受队列
        std::deque<std::string> _recv_list; // 发送队列
        ControlArea *_ctrl = nullptr;
        int _timeout = 0;

    public:
        ShmemClient();
        ~ShmemClient();
        virtual int connectServer(double timeout) override;
        virtual void sendMsg(const std::string &msg) override;
        virtual void closeClient() override;
        virtual std::string recieveMsg() override;

        void *getBroadcastAreaPtr(); // 获取共享内存广播区域首地址
        bool isVaild() const noexcept { return _ctx; }

    private:
        void _reconnect();
        // void _managerThreadFunc();
        // bool _read();
        std::string _readSync();
        // bool _write();
        bool _writeSync(const std::string &msg);
        bool _async();
    };
}