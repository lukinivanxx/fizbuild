#include "BuildSystem.hpp"

#include <stdexcept>

BuildSystem BuildSystem::fromString(std::string_view raw) {
    if (raw == "CMake" || raw == "cmake") {
        return BuildSystem(Type::CMake);
    }
    if (raw == "Meson" || raw == "meson") {
        return BuildSystem(Type::Meson);
    }
    throw std::invalid_argument("Unsupported build system: " + std::string(raw));
}

std::string BuildSystem::toString() const {
    switch (type_) {
        case Type::CMake:
            return "CMake";
        case Type::Meson:
            return "Meson";
    }
    throw std::logic_error("Unknown BuildSystem enum value");
}