#ifndef ITCH_MESSAGES_H
#define ITCH_MESSAGES_H
#include <cstdint>


#pragma pack(push, 1)

struct AddOrderMessage {
    char message_type;        // 1 byte
    uint16_t stock_locate;    // 2 bytes
    uint16_t tracking_number; // 2 bytes
    uint64_t timestamp;       // 8 bytes
    uint64_t order_ref;       // 8 bytes
    char side;                // 1 byte
    uint32_t shares;          // 4 bytes
    char stock[8];            // 8 bytes
    uint32_t price;           // 4 bytes
};

struct DeleteOrderMessage {
    char message_type;        // 1 byte
    uint16_t stock_locate;    // 2 bytes
    uint16_t tracking_number; // 2 bytes
    uint64_t timestamp;       // 8 bytes
    uint64_t order_ref;       // 8 bytes
};

struct OrderExecutedMessage {
    char message_type;        // 1 byte
    uint16_t stock_locate;    // 2 bytes
    uint16_t tracking_number; // 2 bytes
    uint64_t timestamp;       // 8 bytes
    uint64_t order_ref;       // 8 bytes
    uint32_t executed_shares; // 4 bytes
    uint64_t match_number;    // 8 bytes
};

struct OrderCancelMessage {
    char message_type;        // 1 byte
    uint16_t stock_locate;    // 2 bytes
    uint16_t tracking_number; // 2 bytes
    uint64_t timestamp;       // 8 bytes
    uint64_t order_ref;       // 8 bytes
    uint32_t cancelled_shares;// 4 bytes
};

#pragma pack(pop)

#endif