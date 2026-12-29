// Sends the same random orders to OrderBook and to a slow, simple book, and compares the trades.

#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

#include "../src/order_book.hpp"

struct SimpleBook {
    std::vector<Order> waiting;  // oldest first

    bool has(uint64_t id) {
        for (const Order& order : waiting) {
            if (order.id == id) return true;
        }
        return false;
    }

    bool canTrade(const Order& order, const Order& other) {
        if (order.side == other.side) return false;
        if (order.type == OrderType::Market) return true;
        if (order.side == Side::Buy) return other.price <= order.price;
        return other.price >= order.price;
    }

    int findBest(const Order& order) {
        int best = -1;
        for (int i = 0; i < (int)waiting.size(); i++) {
            if (!canTrade(order, waiting[i])) continue;

            if (best == -1) best = i;
            else if (order.side == Side::Buy and waiting[i].price < waiting[best].price) best = i;
            else if (order.side == Side::Sell and waiting[i].price > waiting[best].price) best = i;
        }
        return best;
    }

    std::vector<Trade> submit(Order order) {
        std::vector<Trade> trades;
        if (order.quantity == 0 or has(order.id)) return trades;

        while (order.quantity > 0) {
            int best = findBest(order);
            if (best == -1) break;

            Order& other = waiting[best];
            uint32_t traded = std::min(order.quantity, other.quantity);
            trades.push_back({order.id, other.id, other.price, traded, order.side});

            order.quantity -= traded;
            other.quantity -= traded;
            if (other.quantity == 0) waiting.erase(waiting.begin() + best);
        }

        if (order.quantity > 0 and order.type == OrderType::Limit and order.timeInForce == TimeInForce::Day) {
            waiting.push_back(order);
        }
        return trades;
    }
};

bool same(const std::vector<Trade>& a, const std::vector<Trade>& b) {
    if (a.size() != b.size()) return false;

    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].id != b[i].id or a[i].waiting_id != b[i].waiting_id) return false;
        if (a[i].price != b[i].price or a[i].quantity != b[i].quantity) return false;
        if (a[i].side != b[i].side) return false;
    }
    return true;
}

int main() {
    std::mt19937 rng(7);
    OrderBook book;
    SimpleBook simple;
    size_t total = 0;

    for (uint64_t i = 1; i <= 100000; i++) {
        Order order;
        order.id = rng() % 50 == 0 ? 1 + rng() % i : i;  // sometimes repeat an old id
        order.price = 4990 + rng() % 21;
        order.quantity = 1 + rng() % 100;
        order.side = rng() % 2 == 0 ? Side::Buy : Side::Sell;
        order.type = rng() % 10 == 0 ? OrderType::Market : OrderType::Limit;
        order.timeInForce = rng() % 4 == 0 ? TimeInForce::IOC : TimeInForce::Day;

        std::vector<Trade> trades = book.submit(order);
        if (!same(trades, simple.submit(order)) or book.size() != simple.waiting.size()) {
            std::cout << "FAIL at order " << i << std::endl;
            return 1;
        }
        total += trades.size();
    }

    std::cout << "PASS: 100000 orders, " << total << " trades, 0 mismatches" << std::endl;
    return 0;
}
