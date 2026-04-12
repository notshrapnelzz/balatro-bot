#pragma once
#include <optional>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include "common.h"

using json = nlohmann::json;

struct Round
{
    std::optional<int> hands_left;
    std::optional<int> hands_played;
    std::optional<int> discards_left;
    std::optional<int> discards_used;
    std::optional<int> reroll_cost;
    std::optional<double> chips;
};

void from_json(const json &j, Round &r)
{
    try
    {
        if (j.contains("hands_left") && !j["hands_left"].is_null())
            r.hands_left = j.at("hands_left").get<int>();
        else
            r.hands_left = std::nullopt;
        if (j.contains("hands_played") && !j["hands_played"].is_null())
            r.hands_played = j.at("hands_played").get<int>();
        else
            r.hands_played = std::nullopt;
        if (j.contains("discards_left") && !j["discards_left"].is_null())
            r.discards_left = j.at("discards_left").get<int>();
        else
            r.discards_left = std::nullopt;
        if (j.contains("discards_used") && !j["discards_used"].is_null())
            r.discards_used = j.at("discards_used").get<int>();
        else
            r.discards_used = std::nullopt;
        if (j.contains("reroll_cost") && !j["reroll_cost"].is_null())
            r.reroll_cost = j.at("reroll_cost").get<int>();
        else
            r.reroll_cost = std::nullopt;
        if (j.contains("chips") && !j["chips"].is_null())
            r.chips = j.at("chips").get<double>();
        else
            r.chips = std::nullopt;
    }
    catch (std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void to_json(json &j, const Round &r)
{
    if (r.hands_left.has_value())
        j["hands_left"] = r.hands_left.value();
    if (r.hands_played.has_value())
        j["hands_played"] = r.hands_played.value();
    if (r.discards_left.has_value())
        j["discards_left"] = r.discards_left.value();
    if (r.discards_used.has_value())
        j["discards_used"] = r.discards_used.value();
    if (r.reroll_cost.has_value())
        j["reroll_cost"] = r.reroll_cost.value();
    if (r.chips.has_value())
        j["chips"] = r.chips.value();
}