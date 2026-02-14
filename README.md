# Market Data Feed Parser

A binary market data feed parser for NASDAQ ITCH 5.0 protocol, written in C++17. Parses raw exchange messages and reconstructs a live order book.

## Overview

This project implements a parser that reads binary ITCH messages and updates an order book in real time. In production trading systems, this is how firms receive and process market data from exchanges.

## What is ITCH

ITCH is a protocol used by NASDAQ to broadcast market data. Every time something happens on the exchange (new order, trade, cancellation), a binary message is sent to all subscribers. This parser reads those messages and reconstructs the order book state.

## Supported Message Types

| Type | Code | Description |
|------|------|-------------|
| Add Order | A | New order added to the book |
| Delete Order | D | Order fully removed from the book |
| Order Executed | E | Order partially or fully filled |
| Order Cancel | X | Order partially cancelled |

## Skills Demonstrated

| Skill | Implementation |
|-------|----------------|
| Binary parsing | Reading raw bytes and interpreting as structs |
| Byte order conversion | Big-endian network data to little-endian host |
| Zero-copy parsing | reinterpret_cast for direct memory access |
| Struct packing | pragma pack to match wire format exactly |
| Protocol handling | Message type dispatch and length handling |

## Project Structure

```
feed-parser/
├── include/
│   ├── itch_messages.h   - Message struct definitions
│   ├── itch_parser.h     - Parser class declaration
│   ├── byte_swap.h       - Endianness conversion helpers
│   ├── order_book.h      - Order book from LOB project
│   └── types.h           - Core types
├── src/
│   ├── itch_parser.cpp   - Parser implementation
│   ├── order_book.cpp    - Order book implementation
│   └── main.cpp          - Demo and testing
├── CMakeLists.txt
└── README.md
```

## Building

### Prerequisites
- CMake 3.16+
- C++17 compatible compiler

### Build Commands

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Run

```bash
./feed_parser
```

## How Binary Parsing Works

### The Problem

Exchange data arrives as raw bytes. A 4-byte integer like 100 is sent as

```
00 00 00 64
```

But x86 and ARM processors use little-endian byte order. Reading these bytes directly gives 1677721600 instead of 100.

### The Solution

1. Define packed structs matching the exact wire format
2. Cast raw bytes to struct pointers
3. Swap byte order for multi-byte fields

```cpp
#pragma pack(push, 1)
struct AddOrderMessage {
    char message_type;
    uint16_t stock_locate;
    uint64_t order_ref;
    // ... more fields
};
#pragma pack(pop)

// Parse
const AddOrderMessage* msg = reinterpret_cast<const AddOrderMessage*>(buffer);
uint64_t order_id = swap64(msg->order_ref);
```

## Example Output

```
--- After 1st Add Order ---
ASKS (Sellers):
$50 | 100 shares
BIDS (Buyers):

--- After 2nd Add Order ---
ASKS (Sellers):
$50 | 100 shares
BIDS (Buyers):
$49.5 | 50 shares

--- After Execute 20 shares ---
ASKS (Sellers):
$50 | 100 shares
BIDS (Buyers):
$49.5 | 30 shares
```

## Integration with LOB Simulator

This parser uses the OrderBook class from the LOB Simulator project. The key difference is that we call addOrder with matching disabled since we are reconstructing a book from exchange data where matching already happened.

```cpp
book_.addOrder(order, false);  // false = no matching
```

## Real World Considerations

This is a simplified implementation. Production systems would also handle

- Network socket reading
- Message framing (length prefixes)
- Many more message types (system events, trade messages, etc)
- Multiple symbols
- Sequence number gap detection
- Recovery from missed messages

## Related Projects

- LOB Simulator - Order book with matching engine

## Author

Ashutosh

## License

MIT License