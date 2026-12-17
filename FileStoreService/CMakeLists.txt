cmake_minimum_required(VERSION 3.25)
project(FileStoreService LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(nlohmann_json REQUIRED)
find_path(HTTPLIB_INCLUDE_DIR httplib.h REQUIRED)
find_library(HTTPLIB_LIBRARY cpp-httplib REQUIRED)

add_executable(FileStoreService
    main.cpp

    # Domain - Value Objects
    domain/value_objects/AssignmentName.cpp
    domain/value_objects/BuildSystem.cpp
    domain/value_objects/FileReference.cpp
    domain/value_objects/Id.cpp
    domain/value_objects/Timestamp.cpp

    # Domain - Entities
    domain/entities/Assignment.cpp
    domain/entities/Submission.cpp

    # Application - DTOs
    application/dtos/AssignmentDto.cpp
    application/dtos/SubmissionDto.cpp

    # Application - Use Cases
    application/use_cases/CreateAssignmentUseCase.cpp
    application/use_cases/GetAssignmentSubmissionsUseCase.cpp
    application/use_cases/GetStudentSubmissionsUseCase.cpp
    application/use_cases/ListAssignmentsUseCase.cpp
    application/use_cases/SubmitHomeworkUseCase.cpp

    # Infrastructure
    infrastructure/analysis/HttpAnalysisTrigger.cpp
    infrastructure/analysis/NoOpAnalysisTrigger.cpp
    infrastructure/auth/ConfigPassphraseValidator.cpp
    infrastructure/id/RandomIdGenerator.cpp
    infrastructure/persistence/SqliteAssignmentRepository.cpp
    infrastructure/persistence/SqliteDatabase.cpp
    infrastructure/persistence/SqliteSubmissionRepository.cpp
    infrastructure/storage/LocalVolumeFileStorage.cpp

    # Presentation
    presentation/AssignmentController.cpp
    presentation/HttpErrorMapper.cpp
    presentation/JsonSerializers.cpp
    presentation/SubmissionController.cpp
)

target_include_directories(FileStoreService PRIVATE
    ${HTTPLIB_INCLUDE_DIR}
)

target_compile_options(FileStoreService PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(FileStoreService PRIVATE
    Threads::Threads
    SQLite::SQLite3
    nlohmann_json::nlohmann_json
    ${HTTPLIB_LIBRARY}
)
