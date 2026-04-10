#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include "keys.h"

using json = nlohmann::json;

// Remember Rank is not same as exact specified in API
enum Rank {
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
};

enum Suit {
    H,
    D,
    C,
    S
};

enum Edition {
    FOIL,
    HOLO,
    POLYCHROME,
    NEGATIVE
};

enum Enhancement {
    BONUS,
    MULT,
    WILD,
    GLASS,
    STEEL,
    GOLD,
    LUCKY
};

enum CardSet {
    DEFAULT,
    ENHANCED,
    JOKER,
    TAROT,
    PLANET,
    SPECTRAL,
    VOUCHER,
    BOOSTER
};

enum Seal {
    RED,
    BLUE,
    GOLD,
    PURPLE
};

struct CardValue {
    std::optional<Rank> rank;
    std::optional<Suit> suit;
    std::string effect;
};

struct CardModifier {
    std::optional<Seal> seal;
    std::optional<Edition> edition;
    std::optional<Enhancement> enhancement;
    std::optional<bool> eternal;
    std::optional<int> perishable;
    std::optional<bool> rental; 
};

struct CardState {
    std::optional<bool> debuff;
    std::optional<bool> hidden;
    std::optional<bool> highlight;
};

struct CardCost {
    int sell;
    int buy;
};

struct CardDisplay {
    std::pair<std::string, bool> card;
};

struct Card {
    std::string id;
    std::string key;
    CardSet set;
    std::string label;
    CardValue value;
    CardModifier modifier;
    CardState state;
    CardCost cost;
};

void from_json(const json& j, CardValue& cv) {
    try {
        cv.effect = j.at("effect").get<std::string>();
        if(j.contains("rank") && !j["rank"].is_null()) {
            auto cardRankStr = j.at("rank").get<std::string>();
            if((int)cardRankStr[0] - '0' >= 2 && cardRankStr[0] - '0' <= 10) {
                switch(cardRankStr[0] - '0') {
                    case 2:
                        cv.rank = Rank::TWO;
                        break;
                    case 3:
                        cv.rank = Rank::THREE;
                        break;
                    case 4:
                        cv.rank = Rank::FOUR;
                        break;
                    case 5:
                        cv.rank = Rank::FIVE;
                        break;
                    case 6:
                        cv.rank = Rank::SIX;
                        break;
                    case 7:
                        cv.rank = Rank::SEVEN;
                        break;
                    case 8:
                        cv.rank = Rank::EIGHT;
                        break;
                    case 9:
                        cv.rank = Rank::NINE;
                        break;
                    case 10:
                        cv.rank = Rank::TEN;
                        break;
                }
            }
            else {
                auto cardValueRankEnum = magic_enum::enum_cast<Rank>(cardRankStr);
                cv.rank = cardValueRankEnum.value();
            }
        }
        else {
            cv.rank = std::nullopt;
        }

        if(j.contains("suit") && !j["suit"].is_null()) {
            auto cardSuitRankEnum = magic_enum::enum_cast<Suit>(j.at("suit").get<std::string>());
            cv.suit = cardSuitRankEnum.value();
        }
        else {
            cv.suit = std::nullopt;
        }
    }
    catch (const json::exception& e) {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access& e) {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json& j, CardModifier& cm) {
    try {
        if(j.contains("eternal") && !j["eternal"].is_null())
            cm.eternal = j.at("eternal").get<bool>();
        else
            cm.eternal = std::nullopt;
        if(j.contains("rental") && !j["rental"].is_null())
            cm.rental = j.at("rental").get<bool>();
        else
            cm.rental = std::nullopt;
        if(j.contains("perishable") && !j["perishable"].is_null())
            cm.perishable = j.at("perishable").get<int>();
        else
            cm.perishable = std::nullopt;
        if(j.contains("seal") && !j["seal"].is_null()) {
            auto cardSealEnum = magic_enum::enum_cast<Seal>(j.at("seal").get<std::string>());
            cm.seal = cardSealEnum.value();
        }
        else
            cm.seal = std::nullopt;
        if(j.contains("edition") && !j["edition"].is_null()) {
            auto cardEditionEnum = magic_enum::enum_cast<Edition>(j.at("edition").get<std::string>());
            cm.edition = cardEditionEnum.value();
        }
        else
            cm.edition = std::nullopt;
        if(j.contains("enhancement") && !j["enhancement"].is_null()) {
            auto cardEnhancementEnum = magic_enum::enum_cast<Enhancement>(j.at("enhancement").get<std::string>());
            cm.enhancement = cardEnhancementEnum.value();
        }
        else
            cm.enhancement = std::nullopt;
    }
    catch (const json::exception& e) {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access& e) {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json& j, CardState& cs) {
    try {
        if(j.contains("debuff") && !j["debuff"].is_null()) 
            cs.debuff = j.at("debuff").get<bool>();
        else 
            cs.debuff = std::nullopt;
        if(j.contains("hidden") && !j["hidden"].is_null())
            cs.hidden = j.at("hidden").get<bool>();
        else 
            cs.hidden = std::nullopt;
        if(j.contains("highlight") && !j["highlight"].is_null())
            cs.highlight = j.at("highlight").get<bool>();
        else 
            cs.highlight = std::nullopt;
    }
    catch (const json::exception& e) {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access& e) {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}

void from_json(const json& j, CardCost& cc) {
    try {
        cc.sell = j.at("sell").get<int>();
        cc.buy = j.at("buy").get<int>();
    }
    catch (const json::exception& e) {
        throw std::runtime_error(std::string("Invalid JSON: ") + e.what());
    }
    catch (const std::bad_optional_access& e) {
        throw std::runtime_error("Invalid Value: Enum does not provided value");
    }
}


void from_json(const json& j, Card& c) {
    try {
        c.id = j.at("id").get<std::string>();
        c.key = j.at("key").get<std::string>();
        auto cardSetEnum = magic_enum::enum_cast<CardSet>(j.at("set").get<std::string>());
        c.set = cardSetEnum.value();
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
    catch (const std::exception& e) {
        throw std::runtime_error(e.what());
    }
}

void from_json(const json& j, CardDisplay& cd) {
    try {
        cd.card.first = j.at(0).get<std::string>();
        cd.card.second = j.at(1).get<bool>();
    }
    catch (std::exception& e) {
        throw std::runtime_error(e.what());
    }
}

void to_json(json& j, const CardValue& cv) {
    j = json {
        {"effect", cv.effect} 
    };
    if(cv.rank.has_value()) j["rank"] = magic_enum::enum_name(cv.rank.value());
    if(cv.suit.has_value()) j["suit"] = magic_enum::enum_name(cv.suit.value());
}

void to_json(json& j, const CardModifier& cm) {
    if(cm.seal.has_value()) j["seal"] = magic_enum::enum_name(cm.seal.value());
    if(cm.edition.has_value()) j["edition"] = magic_enum::enum_name(cm.edition.value());
    if(cm.enhancement.has_value()) j["enhancement"] = magic_enum::enum_name(cm.enhancement.value());
    if(cm.eternal.has_value()) j["eternal"] = cm.eternal.value();
    if(cm.perishable.has_value()) j["perishable"] = cm.perishable.value();
    if(cm.rental.has_value()) j["rental"] = cm.rental.value();
}

void to_json(json& j, const CardState& cs) {
    if(cs.debuff.has_value()) j["debuff"] = cs.debuff.value();
    if(cs.hidden.has_value()) j["hidden"] = cs.hidden.value();
    if(cs.highlight.has_value()) j["highlight"] = cs.highlight.value();
}

void to_json(json& j, const CardCost& cc) {
    j = json {
        {"sell", cc.sell},
        {"buy", cc.buy}
    };
}

void to_json(json& j, const Card& c) {
    json j_value, j_modifier, j_state, j_cost;
    to_json(j_value, c.value);
    to_json(j_modifier, c.modifier);
    to_json(j_state, c.state);
    to_json(j_cost, c.cost);
    j = json{
        {"id", c.id},
        {"key", c.key},
        {"set", magic_enum::enum_name(c.set)},
        {"label", c.label},
        {"value", j_value},
        {"modifier", j_modifier},
        {"state", j_state},
        {"cost", j_cost}
    };
}

void to_json(json& j, const CardDisplay& cd) {
    j = json::array({cd.card.first, cd.card.second});
}
