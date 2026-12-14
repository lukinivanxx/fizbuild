#include "GetStudentSubmissionsUseCase.hpp"

#include "../../domain/value_objects/Id.hpp"

GetStudentSubmissionsUseCase::GetStudentSubmissionsUseCase(
    const ISubmissionRepository& submissionRepo)
    : submissionRepo_(submissionRepo) {}

std::vector<SubmissionDto> GetStudentSubmissionsUseCase::execute(
    const GetStudentSubmissionsQuery& query) const {
    StudentId studentId(query.studentId);

    const auto submissions = submissionRepo_.findByStudentId(studentId);

    std::vector<SubmissionDto> result;
    result.reserve(submissions.size());

    for (const auto& submission : submissions) {
        result.push_back(SubmissionDto::fromDomain(submission));
    }

    return result;
}