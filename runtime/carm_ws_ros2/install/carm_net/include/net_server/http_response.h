#pragma once
#include "net_server/common.h"

namespace carm {
namespace net {
class HttpResponse : public HttpResponseRaw {
public:
    using HttpResponseRaw::HttpResponseRaw;
    virtual ~HttpResponse() = default;
};
}  // namespace net
}  // namespace carm