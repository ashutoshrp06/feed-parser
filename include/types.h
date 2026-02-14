#ifndef LOB_TYPES_H
#define LOB_TYPES_H

#include <cstdint>

// Price stored as integer (cents) to avoid floating-point issues
using Price = uint64_t;

// Quantity of shares
using Quantity = int64_t;

// Unique identifier for each order
using OrderId = int64_t;

// Timestamp in nanoseconds since epoch
using Timestamp = uint64_t;

enum class Side {
    buy,
    sell
};

enum class OrderType {
    limit,
    market
};

struct Order {
    Price price;
    Quantity quantity;
    OrderId order_id;
    Timestamp timestamp;
    Side side;
    OrderType order_type;
};

#endif // LOB_TYPES_H