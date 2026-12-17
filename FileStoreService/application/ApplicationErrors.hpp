#pragma once

#include <stdexcept>
#include <string>

class InvalidTeacherPassphraseError : public std::runtime_error {
public:
    explicit InvalidTeacherPassphraseError(
        const std::string& message = "Invalid teacher passphrase")
        : std::runtime_error(message) {}
};

class AssignmentNotFoundError : public std::runtime_error {
public:
    explicit AssignmentNotFoundError(const std::string& assignmentId)
        : std::runtime_error("Assignment not found: " + assignmentId) {}
};

class AnalysisServiceUnavailableError : public std::runtime_error {
public:
    explicit AnalysisServiceUnavailableError(const std::string& details)
        : std::runtime_error("File analysis service error: " + details) {}
};

