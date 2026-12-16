#include "RandomIdGenerator.hpp"

#include <array>
#include <cstdint>
#include <cstdio>

RandomIdGenerator::RandomIdGenerator() {
    std::random_device rd;
    std::seed_seq seq{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
    engine_.seed(seq);
}

std::string RandomIdGenerator::nextId() {
    std::array<std::uint8_t, 16> bytes{};
    {
        std::lock_guard<std::mutex> lock(mutex_);
        std::uniform_int_distribution<std::uint64_t> dist;
        const std::uint64_t hi = dist(engine_);
        const std::uint64_t lo = dist(engine_);
        for (int i = 0; i < 8; ++i) {
            bytes[i] = static_cast<std::uint8_t>((hi >> (i * 8)) & 0xFFU);
            bytes[i + 8] = static_cast<std::uint8_t>((lo >> (i * 8)) & 0xFFU);
        }
    }

    bytes[6] = static_cast<std::uint8_t>((bytes[6] & 0x0FU) | 0x40U);
    bytes[8] = static_cast<std::uint8_t>((bytes[8] & 0x3FU) | 0x80U);

    char buffer[37]{};
    std::snprintf(
        buffer,
        sizeof(buffer),
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        bytes[0], bytes[1], bytes[2], bytes[3],
        bytes[4], bytes[5],
        bytes[6], bytes[7],
        bytes[8], bytes[9],
        bytes[10], bytes[11], bytes[12], bytes[13], bytes[14], bytes[15]);

    return std::string(buffer);
}