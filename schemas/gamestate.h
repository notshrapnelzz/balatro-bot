#pragma once
#include <string>
#include <map>
#include <optional>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include "../logger/logger.h"
#include "common.h"
#include "area.h"
#include "card.h"
#include "blind.h"
#include "area.h"
#include "round.h"
#include "deck.h"
#include "state.h"
#include "hand.h"
#include "stake.h"

using json = nlohmann::json;

struct GameState
{
    State state;
    int round_num;
    int ante_num;
    int money;
    std::optional<Deck> deck;
    std::optional<Stake> stake;
    std::optional<std::string> seed;
    std::optional<bool> won;
    std::optional<std::map<std::string, std::string>> used_vouchers;
    std::optional<std::map<std::string, Hand>> hands;
    std::optional<Round> round;
    std::optional<Blinds> blinds;
    std::optional<Area> jokers;
    std::optional<Area> consumables;
    std::optional<Area> cards;
    std::optional<Area> hand;
    std::optional<Area> shop;
    std::optional<Area> vouchers;
    std::optional<Area> packs;
    std::optional<Area> pack;
};

void from_json(const json &j, GameState &gs)
{
    try
    {
        gs.state = to_enum<State>(j.at("state").get<std::string>());
        gs.round_num = j.at("round_num").get<int>();
        gs.ante_num = j.at("ante_num").get<int>();
        gs.money = j.at("money").get<int>();

        if (j.contains("deck") && !j["deck"].is_null())
            gs.deck = to_enum<Deck>(j.at("deck").get<std::string>());
        else
            gs.deck = std::nullopt;
        if (j.contains("stake") && !j["stake"].is_null())
            gs.stake = to_enum<Stake>(j.at("stake").get<std::string>());
        else
            gs.stake = std::nullopt;
        if (j.contains("seed") && !j["seed"].is_null())
            gs.seed = j.at("seed").get<std::string>();
        else
            gs.seed = std::nullopt;
        if (j.contains("won") && !j["won"].is_null())
            gs.won = j.at("won").get<bool>();
        else
            gs.won = std::nullopt;
        if (j.contains("used_vouchers") && !j["used_vouchers"].is_null())
        {
            json j_used_vouchers = j["used_vouchers"];
            if (j_used_vouchers.is_array())
            {
                gs.used_vouchers = std::map<std::string, std::string>();
            }
            else
            {
                gs.used_vouchers = j.at("used_vouchers").get<std::map<std::string, std::string>>();
            }
        }
        else
            gs.used_vouchers = std::nullopt;
        if (j.contains("hands") && !j["hands"].is_null())
        {
            json j_hands = j["hands"];
            if (j_hands.is_array())
            {
                gs.hands = std::map<std::string, Hand>();
            }
            else
            {
                gs.hands = j.at("hands").get<std::map<std::string, Hand>>();
            }
        }
        else
            gs.hands = std::nullopt;
        if (j.contains("round") && !j["round"].is_null())
            gs.round = j.at("round").get<Round>();
        else
            gs.round = std::nullopt;
        if (j.contains("blinds") && !j["blinds"].is_null())
            gs.blinds = j.at("blinds").get<Blinds>();
        else
            gs.blinds = std::nullopt;
        if (j.contains("jokers") && !j["jokers"].is_null())
            gs.jokers = j.at("jokers").get<Area>();
        else
            gs.jokers = std::nullopt;
        if (j.contains("consumables") && !j["consumables"].is_null())
            gs.consumables = j.at("consumables").get<Area>();
        else
            gs.consumables = std::nullopt;
        if (j.contains("cards") && !j["cards"].is_null())
            gs.cards = j.at("cards").get<Area>();
        else
            gs.cards = std::nullopt;
        if (j.contains("hand") && !j["hand"].is_null())
            gs.hand = j.at("hand").get<Area>();
        else
            gs.hand = std::nullopt;
        if (j.contains("shop") && !j["shop"].is_null())
            gs.shop = j.at("shop").get<Area>();
        else
            gs.shop = std::nullopt;
        if (j.contains("vouchers") && !j["vouchers"].is_null())
            gs.vouchers = j.at("vouchers").get<Area>();
        else
            gs.vouchers = std::nullopt;
        if (j.contains("packs") && !j["packs"].is_null())
            gs.packs = j.at("packs").get<Area>();
        else
            gs.packs = std::nullopt;
        if (j.contains("pack") && !j["pack"].is_null())
            gs.pack = j.at("pack").get<Area>();
        else
            gs.pack = std::nullopt;
    }
    catch (std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void to_json(json &j, const GameState &gs)
{
    j = json{
        {"state", to_string<State>(gs.state)},
        {"round_num", gs.round_num},
        {"ante_num", gs.ante_num},
        {"money", gs.money}};
    if (gs.deck.has_value())
        j["deck"] = to_string(gs.deck.value());
    if (gs.stake.has_value())
        j["stake"] = to_string(gs.stake.value());
    if (gs.seed.has_value())
        j["seed"] = gs.seed.value();
    if (gs.won.has_value())
        j["won"] = gs.won.value();
    if (gs.used_vouchers.has_value())
        j["used_vouchers"] = gs.used_vouchers.value();
    if (gs.hands.has_value())
        j["hands"] = gs.hands.value();
    if (gs.round.has_value())
        j["round"] = gs.round.value();
    if (gs.blinds.has_value())
        j["blinds"] = gs.blinds.value();
    if (gs.jokers.has_value())
        j["jokers"] = gs.jokers.value();
    if (gs.consumables.has_value())
        j["consumables"] = gs.consumables.value();
    if (gs.cards.has_value())
        j["cards"] = gs.cards.value();
    if (gs.hand.has_value())
        j["hand"] = gs.hand.value();
    if (gs.shop.has_value())
        j["shop"] = gs.shop.value();
    if (gs.vouchers.has_value())
        j["vouchers"] = gs.vouchers.value();
    if (gs.packs.has_value())
        j["packs"] = gs.packs.value();
    if (gs.pack.has_value())
        j["pack"] = gs.pack.value();
}