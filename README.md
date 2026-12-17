«ФизBuild» — микросервисная система приёма и автоматической проверки C++-проектов

«ФизBuild» — серверная микросервисная система для управления учебными заданиями, приёма посылок студентов и автоматической проверки сборки C++-проектов (CMake и Meson) в изолированных песочницах.

1. Архитектура и разделение ответственности

Система построена на базе Clean Architecture и Domain-Driven Design (DDD) и разделена на три компонента:

Компонент	Порт по умолчанию	Зона ответственности
API Gateway (Nginx)
	8080	Единая точка входа для клиентов. Маршрутизирует запросы к заданиям и посылкам в FileStoreService, запросы к отчётам проверки — в FileAnalyzeService, отдаёт интерактивную документацию Swagger UI по корневому пути / и преобразует сбои вышестоящих сервисов в структурированные JSON-ответы 502 Bad Gateway.
FileStoreService (C++23)
	8081	Управление сущностями Assignment (задание) и Submission (посылка), аутентификация преподавателя по заголовку X-Teacher-Passphrase, проверка соблюдения дедлайна (isOnTime), хранение метаданных в SQLite (filestore.db), сохранение загруженных файлов на диск (data/artifacts/) и синхронный запуск проверки в FileAnalyzeService.
FileAnalyzeService (C++23)
	8082	Изолированная проверка сборки (CMake или Meson + Ninja) через скрипт scripts/verify_build.sh, сохранение сущностей BuildReport в собственной БД SQLite (fileanalyze.db) и поддержка ручного переопределения вердикта преподавателем (override).


Внутренняя структура слоёв (в обоих C++-сервисах)

• domain/ — доменные сущности (Assignment, Submission, BuildReport), строгие объекты-значения (Id, Timestamp, BuildSystem, FileReference, BuildCheckResult) и интерфейсы репозиториев / инспектора артефактов.
• application/ — сценарии использования (CreateAssignmentUseCase, SubmitHomeworkUseCase, AnalyzeSubmissionUseCase, OverrideBuildReportUseCase и др.), DTO и доменные исключения.
• infrastructure/ — репозитории на базе SQLite3 (режим WAL), запуск скрипта проверки через POSIX posix_spawn, HTTP-клиент (cpp-httplib), генератор UUIDv4 и проверка парольной фразы за константное время.
• presentation/ — HTTP-контроллеры, JSON-сериализаторы (nlohmann::json) и маппинг исключений в HTTP-коды ответа.

2. Сценарии синхронного взаимодействия

1. Создание задания преподавателем (POST /api/assignments):
	• Преподаватель передаёт название задания, дедлайн (dueDate), ожидаемую систему сборки (CMake или Meson) и заголовок X-Teacher-Passphrase.
	• FileStoreService проверяет парольную фразу и сохраняет задание в SQLite.
2. Отправка работы студентом и синхронный анализ (POST /api/assignments/{assignmentId}/submissions):
	• Студент отправляет multipart/form-data с полями studentId и file (.zip, .tar.gz, .tar или одиночный .cpp).
	• FileStoreService проверяет существование задания, вычисляет флаг своевременности сдачи (isOnTime), сохраняет файл с UUID-префиксом в FileStoreService/data/artifacts/.
	• FileStoreService синхронно отправляет POST http://127.0.0.1:8082/api/analyses с параметрами {submissionId, artifactsDirectory, fileReference, expectedBuildSystem}.
	• FileAnalyzeService распаковывает архив во временную песочницу, выполняет сборку (CMake или Meson), сохраняет BuildReport в fileanalyze.db и возвращает 201 Created.
	• FileStoreService фиксирует посылку в filestore.db и возвращает клиенту 201 Created с метаданными посылки и результатом автоматической проверки.
3. Просмотр отчётов и ручное переопределение (GET /api/submissions/{submissionId}/report, PATCH /api/submissions/{submissionId}/report/override):
	• Студент и преподаватель могут запросить подробный лог сборки.
	• Преподаватель может вручную изменить статус проверки (passed) с обязательным комментарием (comment).

3. Отказоустойчивость и обработка сбоев

• Недоступность FileAnalyzeService при сдаче работы (компенсирующий откат):
	• Если FileAnalyzeService остановлен, недоступен по сети, превысил таймаут или вернул код 5xx, HttpAnalysisTrigger выбрасывает AnalysisServiceUnavailableError.
	• SubmitHomeworkUseCase выполняет компенсирующий откат: удаляет только что записанный файл артефакта с диска и не фиксирует запись о посылке в БД, после чего сервис возвращает клиенту 502 Bad Gateway. Это исключает появление «зависших» непроверенных посылок и мусорных файлов на диске.
• Изоляция на уровне API Gateway (Nginx):
	• При падении FileAnalyzeService сценарии чтения заданий (GET /api/assignments) и истории посылок (GET /api/students/{studentId}/submissions) продолжают штатно обслуживаться через FileStoreService.
	• Запросы к эндпоинтам отчётов перехватываются директивой error_page в Nginx и возвращают аккуратный JSON-ответ со статусом 502.

4. Логика песочницы проверки сборки (FileAnalyzeService/scripts/verify_build.sh)

1. Создаётся изолированная временная директория mktemp -d /tmp/fizbuild_sandbox.XXXXXX с гарантированной очисткой через trap ... EXIT при любом завершении скрипта.
2. Архив (.zip, .tar.gz/.tgz, .tar) распаковывается во временный каталог (либо копируется одиночный .cpp-файл), игнорируя служебные каталоги __MACOSX.
3. Выполняется поиск корневой директории проекта, содержащей CMakeLists.txt (для CMake) или meson.build (для Meson), на глубину до 3 уровней вложенности.
4. Проверяется наличие хотя бы одного исходного файла C++ (.cpp, .cc, .cxx).
5. Конфигурирование и компиляция (cmake -S ... -B ... + cmake --build или meson setup + meson compile) запускаются под управлением утилиты timeout (по умолчанию 30 секунд).
6. Коды возврата скрипта строго разделены:
	• 0 — сборка прошла успешно (passed: true);
	• 2 — ошибка в архиве студента, отсутствует файл сборки или ошибка компиляции (записывается в BuildReport как passed: false с выводом компилятора);
	• 1 — внутренняя системная ошибка окружения (возвращается HTTP 500).

5. Требования к окружению и локальный запуск (без Docker)


Важное примечание о целевой ОС

Сервисы рассчитаны на запуск в Debian / Ubuntu Linux (тестировалось на Debian 13 Trixie), поскольку FileAnalyzeService использует системные вызовы POSIX (posix_spawn) и запускает нативные инструменты сборки хост-машины (cmake, meson, ninja, g++). (В промышленной эксплуатации каждый микросервис вместе со своим набором компиляторов упаковывался бы в изолированный контейнерный образ.)

Установка системных зависимостей (Debian / Ubuntu)

bash
sudo apt update
sudo apt install -y build-essential cmake meson ninja-build \
    libsqlite3-dev libcpp-httplib-dev nlohmann-json3-dev \
    nginx unzip zip python3
Use code with caution.

Запуск всей системы одной командой

Из корневой директории проекта выполните:
bash
./run_local.sh
Use code with caution.
Скрипт при необходимости соберёт бинарные файлы C++, сформирует конфигурацию Nginx и запустит все компоненты:
• API Gateway (Nginx) и Swagger UI: http://localhost:8080/
• FileStoreService: http://localhost:8081 (логи: /tmp/fizbuild_run/filestore.log)
• FileAnalyzeService: http://localhost:8082 (логи: /tmp/fizbuild_run/fileanalyze.log)

Остановка всех сервисов

bash
./stop_local.sh
Use code with caution.

Запуск сквозных интеграционных тестов (E2E)

Скрипт автоматически собирает оба сервиса, упаковывает исходные фикстуры из test/fixtures/ во временные .zip-архивы и проверяет все сценарии (успешную и неуспешную сборку CMake/Meson, отклонение неверного пароля преподавателя, ручной override отчёта и откат при падении FileAnalyzeService):
bash
STORE_URL="http://localhost:8080" ANALYZE_URL="http://localhost:8080" ./test/run_e2e_tests.sh
Use code with caution.

6. Документация API и демонстрация

• Интерактивный Swagger UI (при запущенном стеке): http://localhost:8080/
• Спецификация OpenAPI 3.0: docs/openapi.yaml
• Парольная фраза преподавателя по умолчанию: secret-teacher-pass (переопределяется переменной окружения TEACHER_PASSPHRASE)

7. Раскрытие информации об использовании ИИ

При разработке проекта использовалась большая языковая модель (LLM) для генерации шаблонного кода слоёв Clean Architecture на C++23, обёрток над подготовленными запросами SQLite3, спецификации OpenAPI 3.0 и сценариев автоматического E2E-тестирования. Весь сгенерированный код, логика песочницы сборки, обработка граничных случаев (502 Bad Gateway с откатом файлов на диске) и конфигурация маршрутизации Nginx были вручную проверены, отлажены и подтверждены сквозными интеграционными тестами.