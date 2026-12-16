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
    std::mt19937_64 engine_;
    std::mutex mutex_;
};
