#include "itch_parser.h"
#include "order_book.h"
#include "itch_messages.h"
#include <iostream>
#include <cstring>
#include "byte_swap.h"

int main() {
    OrderBook book;
    book.setTradeReporting(false);
    ITCHParser parser(book);
    
    // Create test Add Order message (sell 100 @ $50.00)
    AddOrderMessage add1;
    add1.message_type = 'A';
    add1.stock_locate = 0;
    add1.tracking_number = 0;
    add1.timestamp = swap64(1000);
    add1.order_ref = swap64(1);          // Order ID 1
    add1.side = 'S';                      // Sell
    add1.shares = swap32(100);            // 100 shares
    std::memcpy(add1.stock, "AAPL    ", 8);
    add1.price = swap32(5000);            // $50.00 in cents
    
    // Parse it
    parser.parseMessage(reinterpret_cast<const char*>(&add1), sizeof(add1));
    
    std::cout << "--- After 1st Add Order ---\n";
    book.printBook();
    
    AddOrderMessage add2;
    add2.message_type = 'A';
    add2.stock_locate = 0;
    add2.tracking_number = 0;
    add2.timestamp = swap64(1100);
    add2.order_ref = swap64(2);          // Order ID 1
    add2.side = 'B';                      // Buy
    add2.shares = swap32(50);            // 50 shares
    std::memcpy(add2.stock, "AAPL    ", 8);
    add2.price = swap32(4950);            // $49.50 in cents
    
    // Parse it
    parser.parseMessage(reinterpret_cast<const char*>(&add2), sizeof(add2));
    
    std::cout << "--- After 2nd Add Order ---\n";
    book.printBook();

    DeleteOrderMessage del1;
    del1.message_type='D';
    del1.order_ref=swap64(1);
    del1.stock_locate=0;
    del1.timestamp=swap64(1200);
    del1.tracking_number=0;
    
    // Parse it
    parser.parseMessage(reinterpret_cast<const char*>(&del1), sizeof(del1));
    
    std::cout << "--- After 1st Delete Order ---\n";
    book.printBook();
    

    // Test OrderExecuted - partially fill order 2
    OrderExecutedMessage exec1;
    exec1.message_type = 'E';
    exec1.stock_locate = 0;
    exec1.tracking_number = 0;
    exec1.timestamp = swap64(1300);
    exec1.order_ref = swap64(2);         // Order ID 2
    exec1.executed_shares = swap32(20);  // 20 shares filled
    exec1.match_number = swap64(100);
    
    parser.parseMessage(reinterpret_cast<const char*>(&exec1), sizeof(exec1));
    
    std::cout << "--- After Execute 20 shares of Order 2 ---\n";
    book.printBook();
    
    // Test OrderCancel - cancel remaining 30 shares
    OrderCancelMessage cancel1;
    cancel1.message_type = 'X';
    cancel1.stock_locate = 0;
    cancel1.tracking_number = 0;
    cancel1.timestamp = swap64(1400);
    cancel1.order_ref = swap64(2);
    cancel1.cancelled_shares = swap32(30);
    
    parser.parseMessage(reinterpret_cast<const char*>(&cancel1), sizeof(cancel1));
    
    std::cout << "--- After Cancel 30 shares of Order 2 ---\n";
    book.printBook();
    return 0;
}