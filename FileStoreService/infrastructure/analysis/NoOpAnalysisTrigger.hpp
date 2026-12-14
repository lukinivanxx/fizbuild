#pragma once

#include "../../application/ports/IAnalysisTrigger.hpp"

class NoOpAnalysisTrigger : public IAnalysisTrigger {
public:
    AnalysisTriggerResult triggerAnalysis(
        const Submission& submission,
        BuildSystem expectedBuildSystem) override;
};