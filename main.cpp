#include "src/AdminPanel.h"
#include "src/Router.h"
#include "src/User.h"
#include "src/Order.h"
#include "src/Analytics.h"
#include <iostream>
#include <memory>

int main() {
    std::vector<User> users = {
        {1, "Alice", "alice@example.com", Role::USER},
        {2, "Admin", "admin@example.com", Role::ADMIN},
        {3, "Bob", "bob@example.com", Role::USER},
        {4, "Sara", "sara@example.com", Role::USER}
    };

    std::vector<Order> orders = {
        {101, 1, 120.50, OrderStatus::COMPLETED},
        {102, 3, 75.00, OrderStatus::PENDING},
        {103, 4, 220.00, OrderStatus::COMPLETED},
        {104, 1, 45.00, OrderStatus::COMPLETED},
        {105, 3, 90.00, OrderStatus::CANCELLED}
    };

    Analytics analytics(users, orders);
    AdminPanel panel(users, orders, analytics);

    Router router;
    router.addAdminRoute("/admin", [&panel]() { panel.showDashboard(); });
    router.addAdminRoute("/admin/users", [&panel]() { panel.manageUsers(); });
    router.addAdminRoute("/admin/orders", [&panel]() { panel.manageOrders(); });

    User regularUser = users[0];
    User adminUser = users[1];

    std::cout << "=== Protected Route Demo ===\n";
    std::cout << "Regular user -> /admin: "
              << router.handleRequest("/admin", regularUser) << "\n";
    std::cout << "Admin user -> /admin: "
              << router.handleRequest("/admin", adminUser) << "\n\n";

    panel.run(adminUser);
    return 0;
}
