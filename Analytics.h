#ifndef ANALYTICS_H
#define ANALYTICS_H

#include "User.h"
#include "Order.h"
#include <map>
#include <vector>

struct AnalyticsMetrics {
    int totalUsers = 0;
    int totalOrders = 0;
    int completedOrders = 0;
    double totalRevenue = 0.0;
    std::map<std::string, int> orderTrend;
};

class Analytics {
private:
    const std::vector<User>& users;
    const std::vector<Order>& orders;

public:
    Analytics(const std::vector<User>& users, const std::vector<Order>& orders);
    AnalyticsMetrics calculate() const;
};

#endif
