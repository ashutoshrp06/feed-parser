#include "itch_parser.h"
#include "order_book.h"
#include <arpa/inet.h>  // for ntohl, ntohs
#include "byte_swap.h"

void ITCHParser::handleAddOrder(const AddOrderMessage* msg) {
    uint64_t order_ref = swap64(msg->order_ref);
    uint64_t timestamp = swap64(msg->timestamp);
    uint32_t shares = swap32(msg->shares);
    uint32_t price = swap32(msg->price);

    Order order;
    order.order_id = order_ref;
    order.price=price;
    order.quantity=shares;
    order.timestamp=timestamp;
    order.side = (msg->side == 'B') ? Side::buy : Side::sell;
    order.order_type = OrderType::limit;

    book_.addOrder(order, false);
}

void ITCHParser::handleDeleteOrder(const DeleteOrderMessage* msg) {
    uint64_t order_ref = swap64(msg->order_ref);

    book_.cancelOrder(order_ref);
}

void ITCHParser::handleOrderExecuted(const OrderExecutedMessage* msg) {
    uint64_t order_ref = swap64(msg->order_ref);
    uint32_t executed_shares = swap32(msg->executed_shares);
    
    book_.reduceOrder(order_ref, executed_shares);
}

void ITCHParser::handleOrderCancel(const OrderCancelMessage* msg) {
    uint64_t order_ref = swap64(msg->order_ref);
    uint32_t cancelled_shares = swap32(msg->cancelled_shares);
    
    book_.reduceOrder(order_ref, cancelled_shares);
}

ITCHParser::ITCHParser(OrderBook& book) : book_(book) {}

size_t ITCHParser::parseMessage(const char* buffer, size_t length) {
    // Check if we have at least 1 byte
    if (length < 1) {
        return 0;
    }
    
    // Read message type (1st byte)
    char message_type = buffer[0];
    
    switch (message_type) {
        case 'A': {
            // Add Order
            if (length < sizeof(AddOrderMessage)) {
                return 0;  // Not enough data
            }
            const AddOrderMessage* msg = reinterpret_cast<const AddOrderMessage*>(buffer);
            handleAddOrder(msg);
            return sizeof(AddOrderMessage);
        }
        case 'D': {
            // Delete Order
            if (length < sizeof(DeleteOrderMessage)) {
                return 0;
            }
            const DeleteOrderMessage* msg = reinterpret_cast<const DeleteOrderMessage*>(buffer);
            handleDeleteOrder(msg);
            return sizeof(DeleteOrderMessage);
        }
        case 'E': {
            // Order Executed
            if (length < sizeof(OrderExecutedMessage)) {
                return 0;
            }
            const OrderExecutedMessage* msg = reinterpret_cast<const OrderExecutedMessage*>(buffer);
            handleOrderExecuted(msg);
            return sizeof(OrderExecutedMessage);
        }
        case 'X': {
            // Order Cancel
            if (length < sizeof(OrderCancelMessage)) {
                return 0;
            }
            const OrderCancelMessage* msg = reinterpret_cast<const OrderCancelMessage*>(buffer);
            handleOrderCancel(msg);
            return sizeof(OrderCancelMessage);
        }
        default:
            // Unknown message type - skip 1 byte
            return 1;
    }
}