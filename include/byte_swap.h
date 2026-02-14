#ifndef BYTE_SWAP_H
#define BYTE_SWAP_H

#include <cstdint>
#include <arpa/inet.h>

inline uint16_t swap16(uint16_t val) {
    return ntohs(val);
}

inline uint32_t swap32(uint32_t val) {
    return ntohl(val);
}

inline uint64_t swap64(uint64_t val) {
    return ((val & 0xFF00000000000000ULL) >> 56) |
           ((val & 0x00FF000000000000ULL) >> 40) |
           ((val & 0x0000FF0000000000ULL) >> 24) |
           ((val & 0x000000FF00000000ULL) >> 8)  |
           ((val & 0x00000000FF000000ULL) << 8)  |
           ((val & 0x0000000000FF0000ULL) << 24) |
           ((val & 0x000000000000FF00ULL) << 40) |
           ((val & 0x00000000000000FFULL) << 56);
}

#endif // BYTE_SWAP_H