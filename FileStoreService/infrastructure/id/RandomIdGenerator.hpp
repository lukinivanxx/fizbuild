#pragma once

#include <mutex>
#include <random>
#include <string>

#include "../../application/ports/IIdGenerator.hpp"

class RandomIdGenerator : public IIdGenerator {
public:
    RandomIdGenerator();
    std::string nextId() override;

private:
    std::mutex mutex_;
    std::mt19937_64 rng_;
};
