#pragma once

#include <httplib.h>

#include "../application/use_cases/CreateAssignmentUseCase.hpp"
#include "../application/use_cases/ListAssignmentsUseCase.hpp"

class AssignmentController {
public:
    AssignmentController(
        CreateAssignmentUseCase& createUseCase,
        ListAssignmentsUseCase& listUseCase);

    void registerRoutes(httplib::Server& server);

private:
    CreateAssignmentUseCase& createUseCase_;
    ListAssignmentsUseCase& listUseCase_;
};