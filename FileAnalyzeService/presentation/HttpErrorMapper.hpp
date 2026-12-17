#pragma once

#include <exception>
#include <httplib.h>

void sendErrorResponse(httplib::Response& res, int statusCode, const std::string& message);
void mapExceptionToHttpResponse(const std::exception& ex, httplib::Response& res);
