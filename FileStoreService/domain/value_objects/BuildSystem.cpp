#include "BuildSystem.hpp"

#include <stdexcept>

BuildSystem::BuildSystem(Type type) noexcept : type_(type) {}

BuildSystem BuildSystem::fromString(std::string_view raw) {
    if (raw == "cmake" || raw == "CMake") {
        return BuildSystem(Type::CMake);
    }
    if (raw == "meson" || raw == "Meson") {
        return BuildSystem(Type::Meson);
    }
    throw std::invalid_argument("Unsupported BuildSystem: must be CMake or Meson");
}

BuildSystem::Type BuildSystem::type() const noexcept {
    return type_;
}

std::string BuildSystem::toString() const {
    switch (type_) {
        case Type::CMake: return "CMake";
        case Type::Meson: return "Meson";
    }
    throw std::logic_error("Unknown BuildSystem::Type");
}
