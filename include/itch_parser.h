#ifndef ITCH_PARSER_H
#define ITCH_PARSER_H

#include "itch_messages.h"
#include <cstddef>  // for size_t

class OrderBook;

class ITCHParser {
public:
    ITCHParser(OrderBook& book);
    
    size_t parseMessage(const char* buffer, size_t length);
    
private:
    OrderBook& book_;
    
    void handleAddOrder(const AddOrderMessage* msg);
    void handleDeleteOrder(const DeleteOrderMessage* msg);
    void handleOrderExecuted(const OrderExecutedMessage* msg);
    void handleOrderCancel(const OrderCancelMessage* msg);
};

#endif // ITCH_PARSER_H