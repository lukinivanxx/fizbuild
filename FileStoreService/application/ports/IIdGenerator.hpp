#pragma once

#include <string>

class IIdGenerator {
public:
    virtual ~IIdGenerator() = default;
    virtual std::string nextId() = 0;
};
