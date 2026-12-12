#include "Id.hpp"

#include <stdexcept>
#include <utility>

template <typename Tag>
Id<Tag>::Id(std::string value) : value_(std::move(value)) {
    if (value_.empty()) {
        throw std::invalid_argument("Id cannot be empty");
    }
}

template <typename Tag>
const std::string& Id<Tag>::value() const noexcept {
    return value_;
}

// Explicit instantiations so the linker finds these symbols:
template class Id<AssignmentTag>;
template class Id<SubmissionTag>;
template class Id<StudentTag>;
