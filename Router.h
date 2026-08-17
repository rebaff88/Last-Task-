#ifndef ROUTER_H
#define ROUTER_H

#include "User.h"
#include <functional>
#include <map>
#include <string>

class Router {
private:
    std::map<std::string, std::function<void()>> adminRoutes;

public:
    void addAdminRoute(const std::string& path, std::function<void()> handler);

    // Returns 403 for non-admin users before the handler is executed.
    std::string handleRequest(const std::string& path, const User& currentUser) const;
};

#endif
