#pragma once

#include "../../domain/entities/Submission.hpp"
#include "../../domain/value_objects/BuildSystem.hpp"

struct AnalysisTriggerResult {
    bool triggered = false;
    std::string status;   // e.g., "completed", "failed", or "unavailable"
    std::string message;  // human-readable details or error summary
};

class IAnalysisTrigger {
public:
    virtual ~IAnalysisTrigger() = default;

    virtual AnalysisTriggerResult triggerAnalysis(
        const Submission& submission,
        BuildSystem expectedBuildSystem) = 0;
};
