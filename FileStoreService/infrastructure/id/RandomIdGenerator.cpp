#include "RandomIdGenerator.hpp"

#include <cstdint>
#include <format>

RandomIdGenerator::RandomIdGenerator() {
    std::random_device rd;
    std::seed_seq seed{rd(), rd(), rd(), rd()};
    rng_.seed(seed);
}

std::string RandomIdGenerator::nextId() {
    uint64_t high = 0;
    uint64_t low = 0;
    {
        std::lock_guard lock(mutex_);
        high = rng_();
        low = rng_();
    }

    // Set UUID version 4 and variant 1 bits
    high = (high & 0xFFFFFFFFFFFF0FFFULL) | 0x0000000000004000ULL;
    low = (low & 0x3FFFFFFFFFFFFFFFULL) | 0x8000000000000000ULL;

    return std::format(
        "{:08x}-{:04x}-{:04x}-{:04x}-{:012x}",
        static_cast<uint32_t>(high >> 32),
        static_cast<uint16_t>((high >> 16) & 0xFFFF),
        static_cast<uint16_t>(high & 0xFFFF),
        static_cast<uint16_t>(low >> 48),
        low & 0x0000FFFFFFFFFFFFULL);
}