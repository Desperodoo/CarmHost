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
#include "log_manager.h"
#include <boost/regex.hpp>
#include <functional>
#include <map>
#include <iostream>
#include <memory>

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
#include "Poco/StreamCopier.h"
#include "Poco/URI.h"
#include "Poco/Thread.h"
#include "Poco/Util/ServerApplication.h"

using Poco::Net::HTTPRequest;
using Poco::Net::HTTPResponse;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;
using Poco::Net::SocketStream;

using requestHttpHandleFunc =
        std::function<void(Poco::Net::HTTPServerRequest&, Poco::Net::HTTPServerResponse&)>;
using httpHandleMap = std::map<std::string, std::map<std::string, requestHttpHandleFunc>>;

extern httpHandleMap http_handle_map_;

class HttpHandler : public Poco::Net::HTTPRequestHandler {
public:
    HttpHandler(requestHttpHandleFunc handle_func);
    ~HttpHandler();
    /**
     * @brief
     *
     * @param request
     * @param response
     */
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response);

private:
    requestHttpHandleFunc handle_func_;
};

class HttpHandlerFactory : public Poco::Net::HTTPRequestHandlerFactory {
public:
    HttpHandlerFactory(httpHandleMap handle_map) { handle_map_ = handle_map; }
    ~HttpHandlerFactory() {}
    /**
     * @brief Create a Request Handler object
     *
     * @param request
     * @return Poco::Net::HTTPRequestHandler*
     */
    Poco::Net::HTTPRequestHandler* createRequestHandler(const HTTPServerRequest& request) {
        auto method = request.getMethod();
        auto uri = Poco::URI(request.getURI());
        auto path = uri.getPathAndQuery();

        if (handle_map_.find(method) != handle_map_.end()) {
            for (auto& method_map : handle_map_[method]) {
                boost::regex reg(method_map.first);
                if (boost::regex_match(path, reg)) {
                    return new HttpHandler(handle_map_[method][method_map.first]);
                }
            }
            return new HttpHandler(std::bind(&HttpHandlerFactory::notFound404,
                                             this,
                                             std::placeholders::_1,
                                             std::placeholders::_2));
        }

        return new HttpHandler(std::bind(&HttpHandlerFactory::notFound404,
                                         this,
                                         std::placeholders::_1,
                                         std::placeholders::_2));
    }

private:
    void notFound404(Poco::Net::HTTPServerRequest&, Poco::Net::HTTPServerResponse& res) {
        res.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_NOT_FOUND);
        res.send();
    }
    httpHandleMap handle_map_;
};