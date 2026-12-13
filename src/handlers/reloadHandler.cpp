#include "reloadHandler.hpp"

#include "utils/rules.hpp"
#include "utils/config.hpp"
#include "utils/logger.hpp"
#include "../server/routeRegistrar.hpp"

namespace {
void reloadHandler(const Request& request, Response& response) {
    Config::getInstance().reload();
    Rules::getInstance().reload();

    Logger::getInstance().info("Configuration and rules have been reloaded successfully.");
    response.result(http::status::ok);
    response.set(http::field::content_type, "text/plain");
    response.body() = "The configuration and rules have been reloaded.";
    response.prepare_payload();
}

const RouteRegistrar registrar{http::verb::post, "/api/reload", reloadHandler};

}