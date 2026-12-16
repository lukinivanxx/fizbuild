#include "ConfigPassphraseValidator.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

ConfigPassphraseValidator::ConfigPassphraseValidator(std::string expectedPassphrase)
    : expectedPassphrase_(std::move(expectedPassphrase)) {
    if (expectedPassphrase_.empty()) {
        throw std::invalid_argument("Expected teacher passphrase cannot be empty");
    }
}

bool ConfigPassphraseValidator::isValidTeacherPassphrase(std::string_view passphrase) const {
    const std::size_t maxLen = std::max(expectedPassphrase_.size(), passphrase.size());
    unsigned char diff = static_cast<unsigned char>(
        expectedPassphrase_.size() ^ passphrase.size());

    for (std::size_t i = 0; i < maxLen; ++i) {
        const unsigned char a =
            i < expectedPassphrase_.size()
                ? static_cast<unsigned char>(expectedPassphrase_[i])
                : 0U;
        const unsigned char b =
            i < passphrase.size() ? static_cast<unsigned char>(passphrase[i]) : 0U;
        diff |= static_cast<unsigned char>(a ^ b);
    }

    return diff == 0U;
}