#pragma once

#include <string_view>

class IPassphraseValidator {
public:
    virtual ~IPassphraseValidator() = default;
    virtual bool isValidTeacherPassphrase(std::string_view passphrase) const = 0;
};
