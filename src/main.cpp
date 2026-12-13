#include <iostream>
#include <functional>

#include "utils/config.hpp"
#include "utils/logger.hpp"

#include "server/router.hpp"
#include "server/server.hpp"

#include "handlers/infoHandler.hpp"
#include "handlers/healthzHandler.hpp"
#include "handlers/manifestHandler.hpp"
#include "handlers/downloadHandler.hpp"
#include "handlers/reloadHandler.hpp"

using boost::asio::ip::tcp;

int main(int argc, char* argv[]) {
    uint16_t port = 0;

    if (argc > 1) {
        try {
            port = static_cast<uint16_t>(std::stoi(argv[1]));
        } catch (const std::exception& ex) {
            std::cerr << "Invalid port number: " << argv[1] << std::endl;
            return 1;
        }
    }

    try {
        Config::getInstance().validate();
    } catch (const std::exception& ex) {
        std::cerr << "Failed to start OrionServer: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }

    if (!port && Config::getInstance().has("server.port")) {
        port = Config::getInstance().get<uint16_t>("server.port");
    }

    if (!port) {
        std::cerr << "Port number not specified. Please provide a port number as a command-line argument or in the config file." << std::endl;
        return 1;
    }

    try {
        boost::asio::io_context io_context{};

        // TODO: Implement automatic route registration to eliminate manual endpoint registration.
        // Router::getInstance().addRoute(http::verb::get, "/api/info", infoHandler);
        // Router::getInstance().addRoute(http::verb::get, "/api/healthz", healthzHandler);
        // Router::getInstance().addRoute(http::verb::get, "/api/manifest", manifestHandler);
        // Router::getInstance().addRoute(http::verb::post, "/api/download", downloadHandler);
        // Router::getInstance().addRoute(http::verb::get, "/api/reload", reloadHandler);

        Server server(io_context, port);

        std::cout << "Server is running on port (:" << port << ")" << std::endl;
        Logger::getInstance().info("Server is running on port");
        io_context.run();

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
