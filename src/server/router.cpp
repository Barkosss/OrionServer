#include "router.hpp"

#include "utils/logger.hpp"

#include <optional>

Router& Router::getInstance() {
    static Router instance;
    return instance;
}

void Router::addRoute(http::verb verb, std::string path, Handler handler) {
    if (routes.find(verb) == routes.end()) {
        routes[verb] = {};
    }

    if (routes[verb].find(path) != routes[verb].end()) {
        Logger::getInstance().warning(std::format("The path {} is duplicate with verb {}", path, to_string(verb)));
        return;
    }

    Logger::getInstance().info(std::format("Adding route: {} with verb {}", path, to_string(verb)));
    routes[verb][path] = handler;
}

const Handler* Router::getHandler(http::verb verb, std::string& path) const {
    // http::verb, std::map<std::string, Handler>
    const auto verbIt = routes.find(verb);
    if (verbIt == routes.end()) {
        return nullptr;
    }

    // <std::string, Handler>
    const auto routeIt = verbIt->second.find(path);
    if (routeIt == verbIt->second.end()) {
        return nullptr;
    }

    return &routeIt->second;
}
