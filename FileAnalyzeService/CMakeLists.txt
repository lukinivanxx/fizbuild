cmake_minimum_required(VERSION 3.20)
project(FileAnalyzeService LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(nlohmann_json 3.11.0 REQUIRED)

find_path(HTTPLIB_INCLUDE_DIR httplib.h REQUIRED)
find_library(HTTPLIB_LIBRARY cpp-httplib REQUIRED)

add_executable(FileAnalyzeService
    main.cpp
    domain/value_objects/Id.cpp
    domain/value_objects/Timestamp.cpp
    domain/value_objects/BuildSystem.cpp
    domain/value_objects/FileReference.cpp
    domain/value_objects/BuildCheckResult.cpp
    domain/entities/BuildReport.cpp
    application/dtos/BuildReportDto.cpp
    application/use_cases/AnalyzeSubmissionUseCase.cpp
    application/use_cases/GetBuildReportUseCase.cpp
    application/use_cases/OverrideBuildReportUseCase.cpp
    application/use_cases/ListBuildReportsUseCase.cpp
    infrastructure/inspector/ShellArtifactInspector.cpp
    infrastructure/persistence/SqliteDatabase.cpp
    infrastructure/persistence/SqliteBuildReportRepository.cpp
    infrastructure/id/RandomIdGenerator.cpp
    infrastructure/auth/ConfigPassphraseValidator.cpp
    presentation/HttpErrorMapper.cpp
    presentation/JsonSerializers.cpp
    presentation/BuildReportController.cpp
)

target_include_directories(FileAnalyzeService PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${HTTPLIB_INCLUDE_DIR}
)

target_link_libraries(FileAnalyzeService PRIVATE
    Threads::Threads
    SQLite::SQLite3
    nlohmann_json::nlohmann_json
    ${HTTPLIB_LIBRARY}
)
