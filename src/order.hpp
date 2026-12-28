#pragma once

#include <cstdint>

enum class Side : uint8_t { Buy, Sell };

enum class OrderType : uint8_t { Limit, Market };

enum class TimeInForce : uint8_t { Day, IOC };

struct Order {
    uint64_t id;
    int64_t price;
    uint32_t quantity;
    Side side;
    OrderType type;
    TimeInForce timeInForce;
};

inline bool canWait(const Order& order) {
    return order.timeInForce == TimeInForce::Day and order.type == OrderType::Limit;
}