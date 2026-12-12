#include "Timestamp.hpp"

#include <stdexcept>

template <typename Tag>
Timestamp<Tag>::Timestamp(TimePoint value) : value_(value) {
    if (value_ == TimePoint{}) {
        throw std::invalid_argument("Timestamp cannot be epoch/uninitialized");
    }
}

template <typename Tag>
Timestamp<Tag> Timestamp<Tag>::now() {
    return Timestamp(Clock::now());
}

template <typename Tag>
typename Timestamp<Tag>::TimePoint Timestamp<Tag>::value() const noexcept {
    return value_;
}

// Explicit instantiations for the linker:
template class Timestamp<DueDateTag>;
template class Timestamp<SubmittedAtTag>;
