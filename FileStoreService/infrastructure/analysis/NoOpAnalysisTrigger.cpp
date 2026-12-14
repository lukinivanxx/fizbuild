#include "NoOpAnalysisTrigger.hpp"

AnalysisTriggerResult NoOpAnalysisTrigger::triggerAnalysis(
    const Submission& submission,
    BuildSystem expectedBuildSystem) {
    return AnalysisTriggerResult{
        .triggered = false,
        .status = "skipped",
        .message = "NoOpAnalysisTrigger active for submission " +
                   submission.id().value() +
                   " (expected build system: " + expectedBuildSystem.toString() + ")"};
}