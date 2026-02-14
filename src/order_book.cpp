#include "order_book.h"
#include <iostream>

std::optional<Price> OrderBook::getBestBid() const {
    // Check if empty
    if (bids_.empty()) {
        return std::nullopt;  // No bids exist
    }
    
    // bids_ is sorted descending, so begin() is the highest price
    return bids_.begin()->first;
}

std::optional<Price> OrderBook::getBestAsk() const {
    if (asks_.empty()) {
        return std::nullopt;  // No asks exist
    }
    return asks_.begin()->first;
}

std::optional<Price> OrderBook::getSpread() const {
    auto bestBid=getBestBid();
    auto bestAsk=getBestAsk();
    if (!bestBid || !bestAsk) {
        return std::nullopt;
    }
    return bestAsk.value()-bestBid.value();
}

void OrderBook::printBook() const {
    std::cout<< "ASKS (Sellers):\n";
    for (auto it = asks_.rbegin(); it != asks_.rend(); ++it) {
        Price price = it->first;
        const std::list<Order>& orders = it->second;
        
        // Sum quantity for THIS price level
        Quantity total = 0;
        for (const auto& order : orders) {
            total += order.quantity;
        }
        
        std::cout<< "$" << (price / 100.0) << " | " << total << " shares\n";
    }
    
    std::cout<< "BIDS (Buyers):\n";
    for (auto it = bids_.begin(); it != bids_.end(); ++it) {
        Price price = it->first;
        const std::list<Order>& orders = it->second;
        
        // Sum quantity for THIS price level
        Quantity total = 0;
        for (const auto& order : orders) {
            total += order.quantity;
        }
        
        std::cout<< "$" << (price / 100.0) << " | " << total << " shares\n";
    }
}

bool OrderBook::cancelOrder(OrderId id) {
    auto it=order_lookup_.find(id);
    if (it==order_lookup_.end()) {
        return false;
    }

    OrderLocation& location=it->second;

    if (location.side==Side::buy) {
        auto& order_list=bids_[location.price];
        order_list.erase(location.iterator);
        if (order_list.empty()) {
            bids_.erase(location.price);
        }
    } else {
        auto& order_list=asks_[location.price];
        order_list.erase(location.iterator);
        if (order_list.empty()) {
            asks_.erase(location.price);
        }
    }

    order_lookup_.erase(it);
    
    return true;
}

bool OrderBook::addOrder(const Order& order, bool match) {
    if (order.side==Side::buy) {
        Quantity remaining = order.quantity;
        
        if (match) {
            while (remaining>0 && !asks_.empty()) {
                auto best_ask=asks_.begin();
                Price ask_price=best_ask->first;
                if (order.price<ask_price && order.order_type==OrderType::limit) {
                    break;
                }
                std::list<Order>& order_list = best_ask->second;

                while (remaining>0 && !order_list.empty()) {
                    Order& resting_order=order_list.front();
                    if (resting_order.quantity<=remaining) {
                        if (trade_reporting_) {
                            std::cout << "TRADE: " << resting_order.quantity << " shares @ $" << (ask_price / 100.0)<< " (Order " << order.order_id << " bought from Order " << resting_order.order_id << ")\n";
                        }
                        remaining-=resting_order.quantity;
                        order_lookup_.erase(resting_order.order_id);
                        order_list.pop_front();
                    } else {
                        if (trade_reporting_) {
                            std::cout << "TRADE: " << remaining << " shares @ $" << (ask_price / 100.0)<< " (Order " << order.order_id << " bought from Order " << resting_order.order_id << ")\n";
                        }
                        resting_order.quantity-=remaining;
                        remaining=0;
                    }
                }
                if (order_list.empty()) {
                    asks_.erase(best_ask);
                }
            }
        }
        if (remaining>0 && order.order_type==OrderType::limit) {
            Order resting_order= order;
            resting_order.quantity=remaining;
            bids_[order.price].push_back(resting_order);
            auto it = std::prev(bids_[order.price].end());
            order_lookup_[order.order_id]=OrderLocation{it, order.side, order.price};
        }
    } else {
        Quantity remaining = order.quantity;
        
        if (match) {
            while (remaining>0 && !bids_.empty()) {
                auto best_bid=bids_.begin();
                Price bid_price=best_bid->first;
                if (order.price>bid_price && order.order_type==OrderType::limit) {
                    break;
                }
                std::list<Order>& order_list = best_bid->second;

                while (remaining>0 && !order_list.empty()) {
                    Order& resting_order=order_list.front();
                    if (resting_order.quantity<=remaining) {
                        if (trade_reporting_) {
                            std::cout << "TRADE: " << resting_order.quantity << " shares @ $" << (bid_price / 100.0)<< " (Order " << order.order_id << " sold to Order " << resting_order.order_id << ")\n";
                        }
                        remaining-=resting_order.quantity;
                        order_lookup_.erase(resting_order.order_id);
                        order_list.pop_front();
                    } else {
                        if (trade_reporting_) {
                            std::cout << "TRADE: " << remaining << " shares @ $" << (bid_price / 100.0)<< " (Order " << order.order_id << " sold to Order " << resting_order.order_id << ")\n";
                        }
                        resting_order.quantity-=remaining;
                        remaining=0;
                    }
                }
                if (order_list.empty()) {
                    bids_.erase(best_bid);
                }
            }
        }
        if (remaining>0 && order.order_type==OrderType::limit) {
            Order resting_order= order;
            resting_order.quantity=remaining;
            asks_[order.price].push_back(resting_order);
            auto it = std::prev(asks_[order.price].end());
            order_lookup_[order.order_id]=OrderLocation{it, order.side, order.price};
        }
    }
    return true;
}

void OrderBook::setTradeReporting(bool enabled) {
    trade_reporting_ = enabled;
}

bool OrderBook::reduceOrder(OrderId id, Quantity amount) {
    auto it=order_lookup_.find(id);
    if (it==order_lookup_.end()) {
        return false;
    }

    OrderLocation& location=it->second;
    Order& order = *(location.iterator);
    order.quantity-=amount;

    if (order.quantity <= 0) {
        if (location.side==Side::buy) {
            auto& order_list=bids_[location.price];
            order_list.erase(location.iterator);
            if (order_list.empty()) {
                bids_.erase(location.price);
            }
        } else {
            auto& order_list=asks_[location.price];
            order_list.erase(location.iterator);
            if (order_list.empty()) {
                asks_.erase(location.price);
            }
        }
        order_lookup_.erase(it);
    }
    
    return true;
}