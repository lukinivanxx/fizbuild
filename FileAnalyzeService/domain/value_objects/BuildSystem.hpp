#pragma once

#include <string>
#include <string_view>

class BuildSystem {
public:
    enum class Type { CMake, Meson };

    constexpr explicit BuildSystem(Type type) noexcept : type_(type) {}

    static BuildSystem fromString(std::string_view raw);
    std::string toString() const;

    constexpr Type type() const noexcept { return type_; }
    bool operator==(const BuildSystem&) const = default;

private:
    Type type_;
};