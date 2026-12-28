// The code behind each function named in order_book.hpp.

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
