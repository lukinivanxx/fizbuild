#pragma once

#include <httplib.h>
#include <functional>

void handleHttpErrors(
    httplib::Response& res,
    const std::function<void()>& action);