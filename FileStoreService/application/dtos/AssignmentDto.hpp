#pragma once

#include <chrono>
#include <string>

#include "../../domain/entities/Assignment.hpp"

struct AssignmentDto {
    std::string id;
    std::string name;
    std::chrono::system_clock::time_point dueDate;
    std::string buildSystem;

    static AssignmentDto fromDomain(const Assignment& assignment);
};
