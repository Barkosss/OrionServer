#include "server.hpp"

#include "utils/logger.hpp"

#include <iostream>
#include <boost/url.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>

namespace http = boost::beast::http;

void Server::do_accept() {
    acceptor.async_accept(
        [this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec) {
                boost::beast::flat_buffer buffer;

                http::request<http::string_body> req;
                http::read(socket, buffer, req);

                http::response<http::string_body> res;

                Logger::getInstance().debug(std::format("Incoming request: {} {}", req.method_string(), req.target()));
                handler(req, res);
                Logger::getInstance().debug(std::format("Response: {} {}", res.result_int(), res.reason()));

                Logger::getInstance().info(std::format("Request: {} {}, Response: {} {}", req.method_string(), req.target(), res.result_int(), res.reason()));
                http::write(socket, res);
            }

            do_accept();
        }
    );
}

void Server::handler(const Request& request, Response& response) {
    boost::urls::url_view parsed_url(request.target());
    auto path = parsed_url.path();

    const Handler* handler = Router::getInstance().getHandler(request.method(), path);
    
    if (!handler) {
        response.result(http::status::not_found);
        response.set(http::field::content_type, "text/plain");
        response.body() = "Handler is not found.\n";
        response.prepare_payload();
        return;
    }

    Logger::getInstance().info(std::format("Handling request: {} {}", request.method_string(), path));
    (*handler)(request, response);
}
