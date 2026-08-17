#ifndef ORDER_H
#define ORDER_H

#include <string>

enum class OrderStatus {
    PENDING,
    COMPLETED,
    CANCELLED
};

struct Order {
    int id;
    int userId;
    double amount;
    OrderStatus status;
};

std::string orderStatusToString(OrderStatus status);

#endif
