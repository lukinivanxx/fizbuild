#pragma once

#include <string>
#include <string_view>

class BuildSystem {
public:
    enum class Type {
        CMake,
        Meson
    };

    explicit BuildSystem(Type type) noexcept;
    static BuildSystem fromString(std::string_view raw);

    Type type() const noexcept;
    std::string toString() const;

    bool operator==(const BuildSystem&) const noexcept = default;

private:
    Type type_;
};
