#pragma once
#include "client/schemas/common.h"
#include "client/schemas/card.h"
#include <vector>
#include <optional>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include "logger/logger.h"

using json = nlohmann::json;
struct Area
{
    int count;
    int limit;
    std::optional<int> highlighted_limit;
    std::vector<Card> cards;
};

void from_json(const json &j, Area &a)
{
    try
    {
        a.count = j.at("count").get<int>();
        a.limit = j.at("limit").get<int>();
        a.cards = j.at("cards").get<std::vector<Card>>();
        if (j.contains("highlighted_limit") && !j["highlighted_limit"].is_null())
        {
            a.highlighted_limit = j.at("highlighted_limit").get<int>();
        }
        else
        {
            a.highlighted_limit = std::nullopt;
        }
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void to_json(json &j, const Area &a)
{
    j = json{
        {"count", a.count},
        {"limit", a.limit},
        {"cards", a.cards}};
    if (a.highlighted_limit.has_value())
        j["highlighted_limit"] = a.highlighted_limit.value();
}