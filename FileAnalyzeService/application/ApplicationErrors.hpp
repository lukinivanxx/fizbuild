#pragma once

#include <stdexcept>
#include <string>

class InvalidTeacherPassphraseError : public std::runtime_error {
public:
    explicit InvalidTeacherPassphraseError(
        const std::string& message = "Invalid teacher passphrase")
        : std::runtime_error(message) {}
};

class ReportNotFoundError : public std::runtime_error {
public:
    explicit ReportNotFoundError(const std::string& submissionId)
        : std::runtime_error("Build report not found for submission: " + submissionId) {}
};

class ArtifactInspectionError : public std::runtime_error {
public:
    explicit ArtifactInspectionError(const std::string& details)
        : std::runtime_error("Artifact inspection error: " + details) {}
};