#ifndef ADMIN_PANEL_H
#define ADMIN_PANEL_H

#include "Analytics.h"
#include "Order.h"
#include "User.h"
#include <vector>

class AdminPanel {
private:
    std::vector<User>& users;
    std::vector<Order>& orders;
    Analytics& analytics;

    void printLine() const;
    User* findUser(int id);
    void printUsers() const;
    void printOrders() const;
    void printMetrics() const;

public:
    AdminPanel(std::vector<User>& users,
               std::vector<Order>& orders,
               Analytics& analytics);

    void showDashboard() const;
    void manageUsers();
    void manageOrders();
    void run(const User& currentUser);
};

#endif
