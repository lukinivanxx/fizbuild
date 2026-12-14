#include "ConfigPassphraseValidator.hpp"

#include <cstddef>
#include <stdexcept>
#include <utility>

ConfigPassphraseValidator::ConfigPassphraseValidator(std::string expectedPassphrase)
    : expectedPassphrase_(std::move(expectedPassphrase)) {
    if (expectedPassphrase_.empty()) {
        throw std::invalid_argument("Configured teacher passphrase cannot be empty");
    }
}

bool ConfigPassphraseValidator::isValidTeacherPassphrase(std::string_view passphrase) const {
    if (passphrase.size() != expectedPassphrase_.size()) {
        return false;
    }

    unsigned char diff = 0;
    for (std::size_t i = 0; i < expectedPassphrase_.size(); ++i) {
        diff |= static_cast<unsigned char>(expectedPassphrase_[i]) ^
                static_cast<unsigned char>(passphrase[i]);
    }
    return diff == 0;
}