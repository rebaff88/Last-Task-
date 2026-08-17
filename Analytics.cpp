#include "Analytics.h"

Analytics::Analytics(const std::vector<User>& users,
                     const std::vector<Order>& orders)
    : users(users), orders(orders) {}

AnalyticsMetrics Analytics::calculate() const {
    AnalyticsMetrics metrics;
    metrics.totalUsers = static_cast<int>(users.size());
    metrics.totalOrders = static_cast<int>(orders.size());

    for (const auto& order : orders) {
        const std::string status = orderStatusToString(order.status);
        metrics.orderTrend[status]++;

        if (order.status == OrderStatus::COMPLETED) {
            metrics.completedOrders++;
            metrics.totalRevenue += order.amount;
        }
    }

    return metrics;
}
