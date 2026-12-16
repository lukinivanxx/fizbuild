#pragma once

#include <string>
#include <string_view>

#include "../../application/ports/IPassphraseValidator.hpp"

class ConfigPassphraseValidator : public IPassphraseValidator {
public:
    explicit ConfigPassphraseValidator(std::string expectedPassphrase);

    bool isValidTeacherPassphrase(std::string_view passphrase) const override;

private:
    std::string expectedPassphrase_;
};