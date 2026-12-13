#pragma once
#include "router.hpp"

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>

namespace http = boost::beast::http;

using Request = http::request<http::string_body>;
using Response = http::response<http::string_body>;
using Handler = std::function<void(const Request& req, Response& res)>;

struct RouteRegistrar {
    RouteRegistrar(http::verb verb, std::string path, Handler handler) {
        Router::getInstance().addRoute(verb, std::move(path), std::move(handler));
    }
};