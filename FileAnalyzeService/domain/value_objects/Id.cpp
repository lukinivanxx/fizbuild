#include "Id.hpp"

#include <algorithm>
#include <cctype>

namespace {
bool isOnlyWhitespace(const std::string& str) {
    return std::all_of(str.begin(), str.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
}
}  // namespace

template <typename Tag>
Id<Tag>::Id(std::string value) : value_(std::move(value)) {
    if (value_.empty() || isOnlyWhitespace(value_)) {
        throw std::invalid_argument("Id cannot be empty or whitespace");
    }
}

template class Id<ReportTag>;
template class Id<SubmissionTag>;