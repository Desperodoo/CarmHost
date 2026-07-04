#pragma once
#include <string>
#include <thread>
#include <unordered_map>

#include "net_server/common.h"

namespace carm {
namespace net {
class NetServer : public std::enable_shared_from_this<NetServer> {
public:
    NetServer();
    ~NetServer();

    bool Initialize(int port);

    // Initialize SSL context with certificate and key paths, false if load fails
    bool InitializeSSLContext(const std::string& cert_path,
                              const std::string& key_path,
                              const std::string& ca_path);

    void Start();
    void Stop();

    bool IsRunning() const { return running_; }

    RouterPtr GetRouter() { return router_; }

private:
    template <class DerivedT>
    friend class WebSocketSession;
    template <class DerivedT>
    friend class HttpSession;
    friend class BaseSession;

    void DoAccept();
    void OnAccept(NetErrorCode ec, NetSocket socket);

    NetIOContext ioc_;
    NetAcceptor acceptor_;
    NetSSLContextPtr ssl_context_;
    std::unique_ptr<std::thread> server_thread_;
    RouterPtr router_;

    int port_;
    bool running_;
    bool initialized_;

    // 客户端会话管理
    std::unordered_map<std::string, BaseSessionWeakPtr> sessions_list_;
    std::mutex sessions_mutex_;
};
}  // namespace net
}  // namespace carm
