#pragma once
#include <shared_mutex>

#include "net_server/common.h"

namespace carm {
namespace net {

// This file defines the Router class, which is responsible for managing routes and handling
// incoming HTTP requests It provides methods to add routes and handle requests, using a map to
// store the routes and their associated handlers The Router class is designed to be extended,
// allowing for custom routing logic and request handling The class uses C++20 features such as
// std::function and std::unordered
class Route {
public:
    using Handler = std::function<void(const HttpRequest&, HttpResponse&)>;
    using ConfigurationMap = std::unordered_map<std::string, std::string>;

    Route(const std::string& path, HttpMethod mt, Handler handler, ConfigurationMap&& config = {})
            : path_(path), method_(mt), handler_(std::move(handler)), config_(std::move(config)) {}
    void Invoke(const HttpRequest& req, HttpResponse& res) const {
        // Todo check path/method/config
        if (handler_) handler_(req, res);
    }
    const std::string& path() const { return path_; }
    const HttpMethod& method() const { return method_; }

private:
    std::string path_;
    HttpMethod method_;
    Handler handler_;
    ConfigurationMap config_;
};

class Router {
public:
    using InvaildRouteCallback = std::function<void(const HttpRequest&)>;
    using RouterGuard = std::function<bool(const HttpRequest&)>;

    // Constructor and Destructor
    Router() = default;
    ~Router() = default;

    // Add a route to the router
    void AddRoute(const std::string& path,
                  HttpMethod mt,
                  Route::Handler handler,
                  Route::ConfigurationMap&& config = {});
    void AddRoute(RoutePtr route);
    void AddRoute(Route&& route);

    void DeleteRoute(const std::string& path, const HttpMethod mt);

    // Check if a route exists for the given path and method
    bool IsHit(const std::string& path, const HttpMethod mt) const;
    bool IsHit(const HttpRequest& req) const;

    // Get a route by path and method
    RoutePtr GetRoute(const std::string& path, const HttpMethod mt) const;
    RoutePtr GetRoute(const HttpRequest& req) const;

    // Transmit a request to the appropriate route
    bool Transmit(const HttpRequest& req, HttpResponse& res) const;

    const auto& Routes() const { return routes_; }

    void SetInvalidRouteHandler(InvaildRouteCallback handler) {
        invalid_route_handler_ = std::move(handler);
    }

    void SetBeforeTransmitGuard(RouterGuard hook) { before_hook_ = std::move(hook); }

private:
    // Handle incoming HTTP requests
    InvaildRouteCallback invalid_route_handler_;
    RouterGuard before_hook_;  // hook before request handling

    // Map to store routes
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, RoutePtr> routes_;
};
}  // namespace net
}  // namespace carm
