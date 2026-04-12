#pragma once
#include <vector>
#include <optional>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include "client/schemas/card.h"
#include "client/schemas/common.h"

using json = nlohmann::json;

struct Hand
{
    int order;
    int level;
    double chips;
    double mult;
    int played;
    int played_this_round;
    std::optional<std::vector<CardDisplay>> example;
};

void from_json(const json &j, Hand &h)
{
    try
    {
        h.order = j.at("order").get<int>();
        h.level = j.at("level").get<int>();
        h.chips = j.at("chips").get<double>();
        h.mult = j.at("mult").get<double>();
        h.played = j.at("played").get<int>();
        h.played_this_round = j.at("played").get<int>();

        if (j.contains("example") && !j["example"].is_null())
        {
            h.example = j.at("example").get<std::vector<CardDisplay>>();
        }
    }
    catch (std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void to_json(json &j, const Hand &h)
{
    j = json{
        {"order", h.order},
        {"level", h.level},
        {"chips", h.chips},
        {"mult", h.mult},
        {"played", h.played},
        {"played_this_round", h.played_this_round}};
    if (h.example.has_value())
        j["example"] = h.example.value();
}