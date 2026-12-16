#include "ShellArtifactInspector.hpp"

#include <array>
#include <cstring>
#include <spawn.h>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>
#include <utility>
#include <vector>

#include "../../application/ApplicationErrors.hpp"

extern char** environ;

ShellArtifactInspector::ShellArtifactInspector(
    std::filesystem::path scriptPath,
    int timeoutSeconds)
    : scriptPath_(std::move(scriptPath)),
      timeoutSeconds_(timeoutSeconds) {
    if (!std::filesystem::exists(scriptPath_)) {
        throw std::invalid_argument(
            "Verification script not found: " + scriptPath_.string());
    }
    if (timeoutSeconds_ <= 0) {
        throw std::invalid_argument("timeoutSeconds must be positive");
    }
}

BuildCheckResult ShellArtifactInspector::inspect(
    std::string_view artifactsDirectory,
    const FileReference& fileReference,
    BuildSystem expectedBuildSystem) {
    const std::filesystem::path baseDir(artifactsDirectory);
    const std::filesystem::path artifactPath = baseDir / fileReference.value();

    if (!std::filesystem::exists(artifactPath) ||
        !std::filesystem::is_regular_file(artifactPath)) {
        throw ArtifactInspectionError(
            "Artifact file does not exist: " + artifactPath.string());
    }

    int pipeFds[2];
    if (pipe(pipeFds) != 0) {
        throw ArtifactInspectionError("Failed to create pipe for build verification");
    }

    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    posix_spawn_file_actions_addclose(&actions, pipeFds[0]);
    posix_spawn_file_actions_adddup2(&actions, pipeFds[1], STDOUT_FILENO);
    posix_spawn_file_actions_adddup2(&actions, pipeFds[1], STDERR_FILENO);
    posix_spawn_file_actions_addclose(&actions, pipeFds[1]);

    const std::string scriptStr = scriptPath_.string();
    const std::string artifactStr = artifactPath.string();
    const std::string buildSysStr = expectedBuildSystem.toString();
    const std::string timeoutStr = std::to_string(timeoutSeconds_);

    std::vector<char*> argv = {
        const_cast<char*>(scriptStr.c_str()),
        const_cast<char*>(artifactStr.c_str()),
        const_cast<char*>(buildSysStr.c_str()),
        const_cast<char*>(timeoutStr.c_str()),
        nullptr};

    pid_t pid = 0;
    const int spawnResult = posix_spawn(
        &pid, scriptStr.c_str(), &actions, nullptr, argv.data(), environ);
    posix_spawn_file_actions_destroy(&actions);
    close(pipeFds[1]);

    if (spawnResult != 0) {
        close(pipeFds[0]);
        throw ArtifactInspectionError(
            std::string("Failed to spawn verification script: ") + std::strerror(spawnResult));
    }

    std::string output;
    std::array<char, 1024> buffer{};
    ssize_t bytesRead = 0;
    while ((bytesRead = read(pipeFds[0], buffer.data(), buffer.size())) > 0) {
        output.append(buffer.data(), static_cast<std::size_t>(bytesRead));
    }
    close(pipeFds[0]);

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        throw ArtifactInspectionError("waitpid failed for verification script");
    }

    while (!output.empty() && (output.back() == '\n' || output.back() == '\r')) {
        output.pop_back();
    }
    if (output.empty()) {
        output = "Build verification finished with no output.";
    }

    if (!WIFEXITED(status)) {
        throw ArtifactInspectionError("Verification script terminated abnormally: " + output);
    }

    const int exitCode = WEXITSTATUS(status);
    if (exitCode == 0) {
        return BuildCheckResult(true, std::move(output));
    }
    if (exitCode == 2) {
        return BuildCheckResult(false, std::move(output));
    }

    throw ArtifactInspectionError(
        "Verification script internal error (exit code " + std::to_string(exitCode) +
        "): " + output);
}