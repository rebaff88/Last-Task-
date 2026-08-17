#include "Router.h"

void Router::addAdminRoute(const std::string& path,
                           std::function<void()> handler) {
    adminRoutes[path] = std::move(handler);
}

std::string Router::handleRequest(const std::string& path,
                                  const User& currentUser) const {
    auto route = adminRoutes.find(path);

    if (route == adminRoutes.end()) {
        return "404 Not Found";
    }

    if (currentUser.role != Role::ADMIN) {
        return "403 Forbidden: Admin access required";
    }

    route->second();
    return "200 OK";
}
