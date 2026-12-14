#pragma once

#include <httplib.h>

#include "../application/use_cases/GetAssignmentSubmissionsUseCase.hpp"
#include "../application/use_cases/GetStudentSubmissionsUseCase.hpp"
#include "../application/use_cases/SubmitHomeworkUseCase.hpp"

class SubmissionController {
public:
    SubmissionController(
        SubmitHomeworkUseCase& submitUseCase,
        GetStudentSubmissionsUseCase& studentSubmissionsUseCase,
        GetAssignmentSubmissionsUseCase& assignmentSubmissionsUseCase);

    void registerRoutes(httplib::Server& server);

private:
    SubmitHomeworkUseCase& submitUseCase_;
    GetStudentSubmissionsUseCase& studentSubmissionsUseCase_;
    GetAssignmentSubmissionsUseCase& assignmentSubmissionsUseCase_;
};