#include "AdminPanel.h"
#include <iomanip>
#include <iostream>
#include <limits>

AdminPanel::AdminPanel(std::vector<User>& users,
                       std::vector<Order>& orders,
                       Analytics& analytics)
    : users(users), orders(orders), analytics(analytics) {}

void AdminPanel::printLine() const {
    std::cout << "----------------------------------------\n";
}

User* AdminPanel::findUser(int id) {
    for (auto& user : users) {
        if (user.id == id) return &user;
    }
    return nullptr;
}

void AdminPanel::printUsers() const {
    printLine();
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(18) << "Name"
              << std::setw(28) << "Email"
              << "Role\n";
    printLine();

    for (const auto& user : users) {
        std::cout << std::left
                  << std::setw(6) << user.id
                  << std::setw(18) << user.name
                  << std::setw(28) << user.email
                  << roleToString(user.role) << '\n';
    }
}

void AdminPanel::printOrders() const {
    printLine();
    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(10) << "User ID"
              << std::setw(12) << "Amount"
              << "Status\n";
    printLine();

    for (const auto& order : orders) {
        std::cout << std::left
                  << std::setw(8) << order.id
                  << std::setw(10) << order.userId
                  << "$" << std::setw(11) << std::fixed
                  << std::setprecision(2) << order.amount
                  << orderStatusToString(order.status) << '\n';
    }
}

void AdminPanel::printMetrics() const {
    const AnalyticsMetrics metrics = analytics.calculate();

    printLine();
    std::cout << "REAL-TIME ANALYTICS\n";
    printLine();
    std::cout << "Total users:       " << metrics.totalUsers << '\n';
    std::cout << "Total orders:      " << metrics.totalOrders << '\n';
    std::cout << "Completed orders:  " << metrics.completedOrders << '\n';
    std::cout << "Revenue:           $" << std::fixed
              << std::setprecision(2) << metrics.totalRevenue << '\n';

    std::cout << "\nOrder status trend:\n";
    for (const auto& [status, count] : metrics.orderTrend) {
        std::cout << "  " << std::setw(10) << status
                  << " | " << std::string(count, '#')
                  << " (" << count << ")\n";
    }
}

void AdminPanel::showDashboard() const {
    std::cout << "\n========== ADMIN DASHBOARD ==========\n";
    printMetrics();
    std::cout << "\nUsers\n";
    printUsers();
    std::cout << "\nRecent/core data: Orders\n";
    printOrders();
    std::cout << "=====================================\n";
}

void AdminPanel::manageUsers() {
    while (true) {
        std::cout << "\n--- User Management ---\n";
        std::cout << "1. View users\n";
        std::cout << "2. Edit user\n";
        std::cout << "3. Delete user\n";
        std::cout << "0. Back\n";
        std::cout << "Choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) return;

        if (choice == 1) {
            printUsers();
        } else if (choice == 2) {
            int id;
            std::cout << "User ID: ";
            std::cin >> id;

            User* user = findUser(id);
            if (!user) {
                std::cout << "User not found.\n";
                continue;
            }

            std::cout << "New name: ";
            std::cin >> user->name;

            int role;
            std::cout << "Role (0 = USER, 1 = ADMIN): ";
            std::cin >> role;
            user->role = (role == 1) ? Role::ADMIN : Role::USER;

            std::cout << "User updated successfully.\n";
        } else if (choice == 3) {
            int id;
            std::cout << "User ID to delete: ";
            std::cin >> id;

            auto it = users.begin();
            while (it != users.end() && it->id != id) ++it;

            if (it == users.end()) {
                std::cout << "User not found.\n";
            } else {
                users.erase(it);
                std::cout << "User deleted successfully.\n";
            }
        }
    }
}

void AdminPanel::manageOrders() {
    while (true) {
        std::cout << "\n--- Order Management ---\n";
        std::cout << "1. View orders\n";
        std::cout << "2. Delete order\n";
        std::cout << "0. Back\n";
        std::cout << "Choice: ";

        int choice;
        std::cin >> choice;

        if (choice == 0) return;

        if (choice == 1) {
            printOrders();
        } else if (choice == 2) {
            int id;
            std::cout << "Order ID to delete: ";
            std::cin >> id;

            auto it = orders.begin();
            while (it != orders.end() && it->id != id) ++it;

            if (it == orders.end()) {
                std::cout << "Order not found.\n";
            } else {
                orders.erase(it);
                std::cout << "Order deleted successfully.\n";
            }
        }
    }
}

void AdminPanel::run(const User& currentUser) {
    if (currentUser.role != Role::ADMIN) {
        std::cout << "403 Forbidden: Admin access required.\n";
        return;
    }

    while (true) {
        std::cout << "\n========== ADMIN PANEL ==========\n";
        std::cout << "1. Dashboard / Analytics\n";
        std::cout << "2. Manage Users\n";
        std::cout << "3. Manage Orders\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";

        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1: showDashboard(); break;
            case 2: manageUsers(); break;
            case 3: manageOrders(); break;
            case 0: return;
            default: std::cout << "Invalid choice.\n";
        }
    }
}
