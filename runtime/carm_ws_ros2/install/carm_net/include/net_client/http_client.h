#pragma once

#include <jsoncpp/json/json.h>

#include "net_client/base_client.h"
#include "net_server/common.h"

namespace carm {
namespace net {
class HttpClient : public BaseClient {
public:
    HttpClient(NetClientConfigPtr config);
    ~HttpClient();

    // 同步API
    NetClientResult Get(
            const std::string& url,
            const std::unordered_map<std::string, std::string>& headers = {},
            const std::unordered_map<std::string, std::string>& params = {},
            const std::chrono::milliseconds& timeout = std::chrono::milliseconds::max());

    NetClientResult Post(
            const std::string& url,
            const std::string& data,
            const std::unordered_map<std::string, std::string>& headers = {},
            const std::unordered_map<std::string, std::string>& params = {},
            const std::chrono::milliseconds& timeout = std::chrono::milliseconds::max());

    // 异步API
    void GetAsync(const std::string& url,
                  MessageCallback callback,
                  const std::unordered_map<std::string, std::string>& headers = {},
                  const std::unordered_map<std::string, std::string>& params = {},
                  const std::chrono::milliseconds& timeout = std::chrono::milliseconds::max());

    void PostAsync(const std::string& url,
                   const std::string& data,
                   MessageCallback callback,
                   const std::unordered_map<std::string, std::string>& headers = {},
                   const std::unordered_map<std::string, std::string>& params = {},
                   const std::chrono::milliseconds& timeout = std::chrono::milliseconds::max());

    virtual bool Connect() override {
        // HTTP客户端, 短连接
        return true;
    }

    virtual void Disconnect() override { return; }

    virtual bool IsConnected() const override {
        // 默认未连接
        return false;
    }

    virtual NetClientResult Send(const std::string& url,
                                 const std::string& data,
                                 const std::chrono::milliseconds& timeout) override;
    virtual NetClientResult Send(const std::string& url, const std::string& data) override;
    virtual bool SendAsync(const std::string& url,
                           const std::string& data,
                           MessageCallback callback) override;

    virtual NetClientResult Send(const std::string& data,
                                 const std::chrono::milliseconds& timeout) override;
    virtual NetClientResult Send(const std::string& data) override;
    virtual bool SendAsync(const std::string& data, MessageCallback callback) override;

private:
    // HTTP请求执行
    template <typename RequestBody, typename ResponseBody>
    NetClientResult ExecuteRequest(HttpRequest& req,
                                   const std::unordered_map<std::string, std::string>& params,
                                   const std::chrono::milliseconds& timeout);

    // 异步HTTP请求执行
    template <typename RequestBody, typename ResponseBody>
    void ExecuteRequestAsync(HttpRequest req,
                             MessageCallback callback,
                             const std::unordered_map<std::string, std::string>& params,
                             const std::chrono::milliseconds& timeout);

    // 构建URL
    static std::string BuildUrl(const std::string& path,
                                const std::unordered_map<std::string, std::string>& params);

    // 解析响应
    static NetClientResult ParseResponse(const std::string& responseBody);
};

DEFINE_SMART_PTR(HttpClient)

}  // namespace net
}  // namespace carm
