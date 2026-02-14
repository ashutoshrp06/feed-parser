#ifndef LOB_ORDER_BOOK_H
#define LOB_ORDER_BOOK_H

#include "types.h"
#include <map>
#include <list>
#include <unordered_map>
#include <functional>
#include <optional>

// Stores location info for O(1) order cancellation
struct OrderLocation {
    std::list<Order>::iterator iterator;
    Side side;
    Price price;
};

class OrderBook {
public:
    bool addOrder(const Order& order, bool match = true);
    bool cancelOrder(OrderId id);
    std::optional<Price> getBestBid() const;
    std::optional<Price> getSpread() const;
    std::optional<Price> getBestAsk() const;
    void printBook() const;
    void setTradeReporting(bool enabled);
    bool reduceOrder(OrderId id, Quantity amount);

private:
    // Bids sorted descending (highest price = best bid at begin())
    std::map<Price, std::list<Order>, std::greater<Price>> bids_;
    
    // Asks sorted ascending (lowest price = best ask at begin())
    std::map<Price, std::list<Order>> asks_;
    
    // O(1) lookup for cancellations
    std::unordered_map<OrderId, OrderLocation> order_lookup_;

    // Trade reporting flag
    bool trade_reporting_ = true;
};

#endif // LOB_ORDER_BOOK_H