#include "infoHandler.hpp"

#include "../core/version.hpp"
#include "../utils/config.hpp"
#include "../utils/logger.hpp"
#include "../server/routeRegistrar.hpp"

#include <nlohmann/json.hpp>

namespace {
using nlohmann::json;

void infoHandler(const Request& request, Response& response) {
    const auto& config = Config::getInstance();

    json protocol = {
        {"name", "OrionProtocol"},
        {"version", Orion::PROTOCOL_VERSION},
    };

    json compatibility = {
        {"min_client_version", Orion::MIN_CLIENT_VERSION},
        {"max_client_version", Orion::MAX_CLIENT_VERSION},
    };

    json transfer = {
        {"chunk_size", config.getChunkSize()},
    };

    json synchronization = {
        {"enabled", config.isSynchronizationEnabled()},
    };

    json info = {
        {"name", "orion-mcx"},
        {"version", Orion::VERSION},
        {"protocol", protocol},
        {"compatibility", compatibility},
        {"transfer", transfer},
        {"synchronization", synchronization}
    };

    response.result(http::status::ok);
    response.set(http::field::content_type, "application/json");
    response.body() = info.dump();
    response.prepare_payload();
}

const RouteRegistrar registrar{http::verb::post, "/api/info", infoHandler};

}