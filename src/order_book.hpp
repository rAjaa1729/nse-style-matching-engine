// The order book: every order that is waiting to trade.
// This file says what the book HAS and what it CAN DO.
// The code that does the work is in order_book.cpp.

#pragma once
#include <cstdint>
#include <functional>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>

#include "order.hpp"

// Spot 1: the nickname Level, then the struct Place.
using Level = std::list<Order>;





struct Trade {
    uint64_t id;
    uint64_t waiting_id;
    int64_t price;
    uint32_t quantity;
    Side side;
};


class OrderBook {
public:
    bool add(const Order& order);

    size_t size() const;

    void print() const;

    std::vector<Trade> submit(Order order);

private:
    Trade tradeWithFront(Order& order, Level& level);

    std::map<int64_t, Level, std::greater<int64_t>> bids; // bids are sorted in descending order to keep highest first
    std::map<int64_t, Level> asks;

    std::unordered_map<uint64_t, Level::iterator> places;

};


