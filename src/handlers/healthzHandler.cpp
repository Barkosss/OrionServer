#include "healthzHandler.hpp"

#include "../core/version.hpp"
#include "../utils/logger.hpp"
#include "../server/routeRegistrar.hpp"

#include <nlohmann/json.hpp>

namespace {
void healthzHandler(const Request& request, Response& response) {
    Logger::getInstance().info("Health check requested.");

    nlohmann::json req = {
        {"status", "OK"},
        {"service", "orion-mcx"},
        {"version", Orion::VERSION}
    };

    response.result(http::status::ok);
    response.set(http::field::content_type, "application/json");
    response.body() = req.dump();
    response.prepare_payload();
}

const RouteRegistrar registrar{http::verb::post, "/api/healthz", healthzHandler};

}