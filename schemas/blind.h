#pragma once
#include <optional>
#include <string>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include "common.h"

using json = nlohmann::json;

enum BlindType
{
    BT_SMALL,
    BT_BIG,
    BT_BOSS
};

enum BlindStatus
{
    BS_SELECT,
    BS_CURRENT,
    BS_UPCOMING,
    BS_DEFEATED,
    BS_SKIPPED,
};

struct BlindInfo
{
    BlindType type;
    BlindStatus status;
    std::string name;
    std::string effect;
    double score;
    std::optional<std::string> tag_name;
    std::optional<std::string> tag_effect;
};

struct Blinds
{
    BlindInfo chotu;
    BlindInfo big;
    BlindInfo boss;
};

void from_json(const json &j, BlindInfo &b)
{
    try
    {
        b.type = to_enum<BlindType>(j.at("type").get<std::string>());
        b.status = to_enum<BlindStatus>(j.at("status").get<std::string>());
        b.name = j.at("name").get<std::string>();
        b.effect = j.at("effect").get<std::string>();
        b.score = j.at("score").get<double>();
    }
    catch (const json::exception &e)
    {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access &e)
    {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }

    if (j.contains("tag_name") && !j["tag_name"].is_null())
    {
        b.tag_name = j.at("tag_name").get<std::string>();
    }
    else
    {
        b.tag_name = std::nullopt;
    }
    if (j.contains("tag_effect") && !j["tag_effect"].is_null())
    {
        b.tag_effect = j.at("tag_effect").get<std::string>();
    }
    else
    {
        b.tag_effect = std::nullopt;
    }
}

void from_json(const json &j, Blinds &b)
{
    try
    {
        auto smallBlindJson = j.at("small").get<json>();
        auto bigBlindJson = j.at("big").get<json>();
        auto bossBlindJson = j.at("boss").get<json>();
        from_json(smallBlindJson, b.chotu);
        from_json(bigBlindJson, b.big);
        from_json(bossBlindJson, b.boss);
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void to_json(json &j, const BlindInfo &b)
{
    j = json{
        {"type", to_string<BlindType>(b.type)},
        {"status", to_string<BlindStatus>(b.status)},
        {"name", b.name},
        {"effect", b.effect},
        {"score", b.score}};
    if (b.tag_name.has_value())
        j["tag_name"] = b.tag_name.value();
    if (b.tag_effect.has_value())
        j["tag_effect"] = b.tag_effect.value();
}

void to_json(json &j, const Blinds &b)
{
    json j_small, j_big, j_boss;
    to_json(j_small, b.chotu);
    to_json(j_big, b.big);
    to_json(j_boss, b.boss);
    j = json{
        {"small", j_small},
        {"big", j_big},
        {"boss", j_boss}};
}
