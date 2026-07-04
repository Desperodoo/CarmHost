#pragma once
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/ssl/ssl_stream.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <memory>

#include "carm_utilities/def.h"

namespace carm {
namespace net {
// aliases for convenience
namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;  // from <boost/asio/ssl.hpp>
using tcp = net::ip::tcp;

// net aliases
using NetWsCloseCode = websocket::close_code;
using NetErrorCode = beast::error_code;
using NetAcceptor = tcp::acceptor;
using NetIOContext = net::io_context;
using NetSSLContext = ssl::context;
using NetTcpStream = beast::tcp_stream;
using NetSSLStream = beast::ssl_stream<beast::tcp_stream>;
using NetWsStream = websocket::stream<beast::tcp_stream>;
using NetWsSSLStream = websocket::stream<beast::ssl_stream<beast::tcp_stream>>;
using NetFlatBuffer = beast::flat_buffer;
using NetSocket = tcp::socket;
using NetResolver = tcp::resolver;
using NetIOContextStrand = net::io_context::strand;
using NetSteadyTimer = net::steady_timer;

DEFINE_SMART_PTR(NetAcceptor)
DEFINE_SMART_PTR(NetIOContext)
DEFINE_SMART_PTR(NetSSLContext)
DEFINE_SMART_PTR(NetTcpStream)
DEFINE_SMART_PTR(NetSSLStream)
DEFINE_SMART_PTR(NetWsStream)
DEFINE_SMART_PTR(NetWsSSLStream)
DEFINE_SMART_PTR(NetFlatBuffer)
DEFINE_SMART_PTR(NetSocket)
DEFINE_SMART_PTR(NetResolver)
DEFINE_SMART_PTR(NetIOContextStrand)
DEFINE_SMART_PTR(NetSteadyTimer)

// HTTP method type
using HttpMethod = http::verb;
using HttpStatus = http::status;
using HttpField = http::field;
using HttpBody = http::string_body;

// Forward declarations
using HttpRequestRaw = http::request<http::string_body>;
using HttpRequestParser = http::request_parser<http::string_body>;
using HttpResponseRaw = http::response<http::string_body>;
using HttpResponseParser = http::response_parser<http::string_body>;

DEFINE_SMART_PTR_DECLARATION(HttpRequest)
DEFINE_SMART_PTR_DECLARATION(HttpResponse)
DEFINE_SMART_PTR_DECLARATION(NetServer)
DEFINE_SMART_PTR_DECLARATION(BaseSession)
DEFINE_SMART_PTR_DECLARATION(Route)
DEFINE_SMART_PTR_DECLARATION(Router)
}  // namespace net
}  // namespace carm
