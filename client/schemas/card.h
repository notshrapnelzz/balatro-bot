#pragma once
#include "client/schemas/common.h"
#include "client/schemas/keys.h"
#include <string>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>

using json = nlohmann::json;

enum Rank
{
    RK_2,
    RK_3,
    RK_4,
    RK_5,
    RK_6,
    RK_7,
    RK_8,
    RK_9,
    RK_T,
    RK_J,
    RK_Q,
    RK_K,
    RK_A
};

enum Suit
{
    SU_H,
    SU_D,
    SU_C,
    SU_S
};

enum Edition
{
    ED_FOIL,
    ED_HOLO,
    ED_POLYCHROME,
    ED_NEGATIVE
};

enum Enhancement
{
    EN_BONUS,
    EN_MULT,
    EN_WILD,
    EN_GLASS,
    EN_STEEL,
    EN_GOLD,
    EN_LUCKY
};

enum CardSet
{
    CS_DEFAULT,
    CS_ENHANCED,
    CS_JOKER,
    CS_TAROT,
    CS_PLANET,
    CS_SPECTRAL,
    CS_VOUCHER,
    CS_BOOSTER
};

enum Seal
{
    SL_RED,
    SL_BLUE,
    SL_GOLD,
    SL_PURPLE
};

struct CardValue
{
    std::optional<Rank> rank;
    std::optional<Suit> suit;
    std::string effect;
};

struct CardModifier
{
    std::optional<Seal> seal;
    std::optional<Edition> edition;
    std::optional<Enhancement> enhancement;
    std::optional<bool> eternal;
    std::optional<int> perishable;
    std::optional<bool> rental;
};

struct CardState
{
    std::optional<bool> debuff;
    std::optional<bool> hidden;
    std::optional<bool> highlight;
};

struct CardCost
{
    int sell;
    int buy;
};

struct CardDisplay
{
    std::pair<std::string, bool> card;
};

struct Card
{
    int id;
    std::string key;
    CardSet set;
    std::string label;
    CardValue value;
    CardModifier modifier;
    CardState state;
    CardCost cost;
};

void from_json(const json &j, CardValue &cv)
{
    try
    {
        cv.effect = j.at("effect").get<std::string>();
        if (j.contains("rank") && !j["rank"].is_null())
        {
            cv.rank = to_enum<Rank>(j["rank"].get<std::string>());
        }
        else
        {
            cv.rank = std::nullopt;
        }

        if (j.contains("suit") && !j["suit"].is_null())
        {
            cv.suit = to_enum<Suit>(j["suit"].get<std::string>());
        }
        else
        {
            cv.suit = std::nullopt;
        }
    }
    catch (const json::exception &e)
    {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access &e)
    {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json &j, CardModifier &cm)
{
    try
    {
        if (j.is_array())
        {
            cm.eternal = std::nullopt;
            cm.rental = std::nullopt;
            cm.perishable = std::nullopt;
            cm.seal = std::nullopt;
            cm.edition = std::nullopt;
            cm.enhancement = std::nullopt;
            return;
        }
        if (j.contains("eternal") && !j["eternal"].is_null())
            cm.eternal = j.at("eternal").get<bool>();
        else
            cm.eternal = std::nullopt;
        if (j.contains("rental") && !j["rental"].is_null())
            cm.rental = j.at("rental").get<bool>();
        else
            cm.rental = std::nullopt;
        if (j.contains("perishable") && !j["perishable"].is_null())
            cm.perishable = j.at("perishable").get<int>();
        else
            cm.perishable = std::nullopt;
        if (j.contains("seal") && !j["seal"].is_null())
            cm.seal = to_enum<Seal>(j["seal"].get<std::string>());
        else
            cm.seal = std::nullopt;
        if (j.contains("edition") && !j["edition"].is_null())
            cm.edition = to_enum<Edition>(j["edition"].get<std::string>());
        else
            cm.edition = std::nullopt;
        if (j.contains("enhancement") && !j["enhancement"].is_null())
            cm.enhancement = to_enum<Enhancement>(j["enhancement"].get<std::string>());
        else
            cm.enhancement = std::nullopt;
    }
    catch (const json::exception &e)
    {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access &e)
    {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json &j, CardState &cs)
{
    try
    {
        if (j.is_array())
        {
            cs.debuff = std::nullopt;
            cs.hidden = std::nullopt;
            cs.highlight = std::nullopt;
            return;
        }
        if (j.contains("debuff") && !j["debuff"].is_null())
            cs.debuff = j.at("debuff").get<bool>();
        else
            cs.debuff = std::nullopt;
        if (j.contains("hidden") && !j["hidden"].is_null())
            cs.hidden = j.at("hidden").get<bool>();
        else
            cs.hidden = std::nullopt;
        if (j.contains("highlight") && !j["highlight"].is_null())
            cs.highlight = j.at("highlight").get<bool>();
        else
            cs.highlight = std::nullopt;
    }
    catch (const json::exception &e)
    {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access &e)
    {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json &j, CardCost &cc)
{
    try
    {
        cc.sell = j.at("sell").get<int>();
        cc.buy = j.at("buy").get<int>();
    }
    catch (const json::exception &e)
    {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access &e)
    {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json &j, Card &c)
{
    try
    {
        c.id = j.at("id").get<int>();
        c.key = j.at("key").get<std::string>();
        c.set = to_enum<CardSet>(j.at("set").get<std::string>());
        c.label = j.at("label").get<std::string>();
        auto cardValueJson = j.at("value").get<json>();
        from_json(cardValueJson, c.value);
        auto cardModifierJson = j.at("modifier").get<json>();
        from_json(cardModifierJson, c.modifier);
        auto cardStateJson = j.at("state").get<json>();
        from_json(cardStateJson, c.state);
        auto cardCostJson = j.at("cost").get<json>();
        from_json(cardCostJson, c.cost);
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void from_json(const json &j, CardDisplay &cd)
{
    try
    {
        cd.card.first = j.at(0).get<std::string>();
        cd.card.second = j.at(1).get<bool>();
    }
    catch (std::exception &e)
    {
        throw std::runtime_error(e.what());
    }
}

void to_json(json &j, const CardValue &cv)
{
    j = json{
        {"effect", cv.effect}};
    if (cv.rank.has_value())
        j["rank"] = to_string<Rank>(cv.rank.value());
    if (cv.suit.has_value())
        j["suit"] = to_string<Suit>(cv.suit.value());
}

void to_json(json &j, const CardModifier &cm)
{
    if (cm.seal.has_value())
        j["seal"] = to_string<Seal>(cm.seal.value());
    if (cm.edition.has_value())
        j["edition"] = to_string<Edition>(cm.edition.value());
    if (cm.enhancement.has_value())
        j["enhancement"] = to_string<Enhancement>(cm.enhancement.value());
    if (cm.eternal.has_value())
        j["eternal"] = cm.eternal.value();
    if (cm.perishable.has_value())
        j["perishable"] = cm.perishable.value();
    if (cm.rental.has_value())
        j["rental"] = cm.rental.value();
}

void to_json(json &j, const CardState &cs)
{
    if (cs.debuff.has_value())
        j["debuff"] = cs.debuff.value();
    if (cs.hidden.has_value())
        j["hidden"] = cs.hidden.value();
    if (cs.highlight.has_value())
        j["highlight"] = cs.highlight.value();
}

void to_json(json &j, const CardCost &cc)
{
    j = json{
        {"sell", cc.sell},
        {"buy", cc.buy}};
}

void to_json(json &j, const Card &c)
{
    json j_value, j_modifier, j_state, j_cost;
    to_json(j_value, c.value);
    to_json(j_modifier, c.modifier);
    to_json(j_state, c.state);
    to_json(j_cost, c.cost);
    j = json{
        {"id", c.id},
        {"key", c.key},
        {"set", to_string(c.set)},
        {"label", c.label},
        {"value", j_value},
        {"modifier", j_modifier},
        {"state", j_state},
        {"cost", j_cost}};
}

void to_json(json &j, const CardDisplay &cd)
{
    j = json::array({cd.card.first, cd.card.second});
}
