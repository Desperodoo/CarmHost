#pragma once

#include <map>

#include "net_server/common.h"

namespace carm {
namespace net {
class HttpRequest : public HttpRequestRaw {
public:
    using HttpRequestRaw::HttpRequestRaw;
    virtual ~HttpRequest() = default;
    std::string GetParam(const std::string& key, const std::string& default_value = "") const;
    std::string GetPath() const;
    std::string GetHeader(const std::string& name) const;

    void DoParse();

    auto& GetParams() const { return params_; }

private:
    void ParseUrlParams();

    // url params
    std::string path_;
    std::unordered_map<std::string, std::string> params_;
};
}  // namespace net
}  // namespace carm