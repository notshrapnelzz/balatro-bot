#pragma once

#include <string>
#include <stdexcept>
#include "client/schemas/common.h"
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>

using json = nlohmann::json;

enum class ErrorCode
{
    ER_INTERNAL_ERROR = -32000,
    ER_NOT_ALLOWED = -32003,
    ER_INVALID_STATE = -32002,
    ER_BAD_REQUEST = -32001
};

template <>
struct magic_enum::customize::enum_range<ErrorCode>
{
    static constexpr int min = -33000;
    static constexpr int max = -30000;
};

struct ApiError
{
    std::string name;
    std::string message;
    ErrorCode code;
};

class ApiException : public std::runtime_error
{
public:
    ApiError error;

    explicit ApiException(const ApiError &err)
        : std::runtime_error(err.message), error(err) {}
};

void from_json(const json &j, ApiError &e)
{
    if (j.contains("data") && j["data"].contains("name"))
    {
        j["data"].at("name").get_to(e.name);
    }

    j.at("message").get_to(e.message);

    int code_val = j.at("code").get<int>();
    if (auto code_opt = magic_enum::enum_cast<ErrorCode>(code_val))
    {
        e.code = to_enum<ErrorCode>(j.at("data").at("name"));
    }
    else
    {
        throw std::runtime_error("Unknown API Error Code: " + std::to_string(code_val));
    }
}

void to_json(json &j, const ApiError &e)
{
    j = json{
        {"data", {{"name", e.name}}},
        {"message", e.message},
        {"code", static_cast<int>(e.code)}};
}
