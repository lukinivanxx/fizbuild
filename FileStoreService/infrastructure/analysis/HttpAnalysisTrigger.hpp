#pragma once

#include <filesystem>
#include <string>

#include "../../application/ports/IAnalysisTrigger.hpp"

class HttpAnalysisTrigger : public IAnalysisTrigger {
public:
    HttpAnalysisTrigger(
        std::string host,
        int port,
        std::filesystem::path artifactsDirectory,
        int timeoutSeconds = 40);

    AnalysisTriggerResult triggerAnalysis(
        const Submission& submission,
        BuildSystem expectedBuildSystem) override;

private:
    std::string host_;
    int port_;
    std::string canonicalArtifactsDir_;
    int timeoutSeconds_;
};
