// The code behind each function named in order_book.hpp.

#include <algorithm>
#include <iostream>
#include <iterator>

#include "order_book.hpp"

// Spot 4: the code of add, then size, then print.

bool OrderBook::add(const Order& order) {

    if (places.find(order.id) != places.end()) {
        return false;
    }

    Side side = order.side;
    int64_t price = order.price;
    Level& level = side == Side::Buy ? bids[price] : asks[price];
    level.push_back(order);
    places[order.id] = std::prev(level.end());
    return true;
}

size_t OrderBook::size() const {
    return places.size();
}

void OrderBook::print() const {
    std::cout << "Bids:" << std::endl;
    for (const auto& it : bids) {
        const Level& level = it.second;
        for (const Order& order : level) {
            std::cout << "  " << order.id << " " << order.price << " " << order.quantity << std::endl;
        }
    }

    std::cout << "Asks:" << std::endl;
    for (const auto& it : asks) {
        const Level& level = it.second;
        for (const Order& order : level) {
            std::cout << "  " << order.id << " " << order.price << " " << order.quantity << std::endl;
        }
    }

}

// Does one trade between a new order and whoever is first in a queue.
// If the waiting order has nothing left afterwards, it leaves the book.
//
// order: the new order; its quantity gets smaller by what was traded
// level: the queue at the best price on the other side (must not be empty)
//
// Example: the new order needs 170 and the front order has 40.
// They trade 40, the front order is finished, and the new order still needs 130.
Trade OrderBook::tradeWithFront(Order& order, Level& level) {
    Order& front = level.front();
    uint32_t traded = std::min(order.quantity, front.quantity);

    // The price is always the waiting order's price.
    Trade trade{order.id, front.id, front.price, traded, order.side};

    order.quantity -= traded;
    front.quantity -= traded;

    if (front.quantity == 0) {
        places.erase(front.id);  // first, because pop_front destroys front
        level.pop_front();
    }
    return trade;
}

// Takes a new order, trades as much of it as possible, and deals with the rest.
// Returns the trades in the order they happened (empty if nothing traded).
//
// order: the new order; this is our own copy, because its quantity changes
//
// Example: sellers wait with 40 and 60 at 5010. A buyer wants 120 at up to 5015.
// Result: trades of 40 and 60, and the last 20 wait in the book.
std::vector<Trade> OrderBook::submit(Order order) {
    std::vector<Trade> trades;

    // Nothing to do for an empty order or an id that is already waiting.
    if (order.quantity == 0 || places.find(order.id) != places.end()) {
        return trades;
    }

    bool isLimit = order.type == OrderType::Limit;

    if (order.side == Side::Buy) {
        // A buyer trades with sellers, cheapest first.
        while (order.quantity > 0 && !asks.empty()) {
            auto best = asks.begin();
            if (isLimit && best->first > order.price) break;  // too expensive

            trades.push_back(tradeWithFront(order, best->second));
            if (best->second.empty()) asks.erase(best);
        }
    } else {
        // A seller trades with buyers, highest price first.
        while (order.quantity > 0 && !bids.empty()) {
            auto best = bids.begin();
            if (isLimit && best->first < order.price) break;  // pays too little

            trades.push_back(tradeWithFront(order, best->second));
            if (best->second.empty()) bids.erase(best);
        }
    }

    // The leftover joins the book only if this kind of order may wait.
    if (order.quantity > 0 && canWait(order)) {
        add(order);
    }
    return trades;
}
