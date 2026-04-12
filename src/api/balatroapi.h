#pragma once
#include <nlohmann/json.hpp>
#include <magic_enum/magic_enum.hpp>
#include <string>
#include <optional>
// #include <curl/curl.h>
#include "../../enums/methods.h"
#include "../../logger/logger.h"
#include "../../schemas/error.h"

using json = nlohmann::json;
const std::string URL = "http://127.0.0.1:12346";

#include <iostream>
#include <string>
#include <curl/curl.h>

using json = nlohmann::json;

class RpcSession {
private:
    CURL* curl;
    struct curl_slist* headers = nullptr;

    std::string response_buffer;
    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
        size_t total = size * nmemb;
        static_cast<std::string*>(userp)->append(static_cast<char*>(contents), total);
        return total;
    }

public:
    RpcSession(const std::string& url) {
        curl = curl_easy_init();
        if (curl) {
            headers = curl_slist_append(headers, "Content-Type: application/json");
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_buffer);
            
            curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);
        }
    }
    ~RpcSession() {
        if (headers) curl_slist_free_all(headers);
        if (curl) curl_easy_cleanup(curl);
    }

    json request(const std::string& method, std::optional<json> params = std::nullopt, int id = 1) {
        if (!curl) return {{"error", "CURL not initialized"}};

        response_buffer.clear();
        json body = {
            {"jsonrpc", "2.0"},
            {"method", method},
            {"id", id}
        };
        if(params.has_value()) {
            body["params"] = params.value();
        }

        std::string payload = body.dump();
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
        CURLcode res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            return {{"error", curl_easy_strerror(res)}};
        }
        return json::parse(response_buffer);
    }
};

struct BalatroAPI {
    RpcSession session = RpcSession(URL);

    void getHealth() {
        auto method = to_string<BalatrobotMethod>(bm_health);
        json response = session.request(method);
        if(response.contains("result")) {
            json jc = response["result"].get<json>();
            if(jc.contains("status") && jc["status"].get<std::string>() == "ok") {
                logMsg("Health Check Successful!");
                return;
            }
        }
        logMsg("Health Check Unsuccessful! :(");
    }

    json startNewRun(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_start);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Run Started Successfully!");
            return gameState;
        }
        else {
            logMsg("Run Not Started :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json goToMenu() {
        auto method = to_string<BalatrobotMethod>(bm_menu);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Menu reached Successfully!");
            return gameState;
        }
        logMsg("Menu not reached :(");
        json empty = {};
        return empty;
    }




    json selectBlind() {
        auto method = to_string<BalatrobotMethod>(bm_select);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Blind Selected Successfully!");
            return gameState;
        }
        else {
            logMsg("Blind Not Selected :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json playHand(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_play);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Hand Played Successfully!");
            return gameState;
        }
        else {
            logMsg("Hand Not Played :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json discardHand(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_discard);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Hand Discarded Successfully!");
            return gameState;
        }
        else {
            logMsg("Hand Not Discarded :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json rearrangeCards(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_rearrange);
        logMsg(method);
        logMsg(static_cast<std::string>(params_json.begin().key()) + " is being rearranged.");
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Rearranged " + static_cast<std::string>(params_json.begin().key()) +  " Successfully!");
            return gameState;
        }
        else {
            logMsg("Not Rearranged :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json useCard(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_use);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Used Consumable Successfully!");
            return gameState;
        }
        else {
            logMsg("Consumable Not used :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json addCard(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_add);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Card added Successfully!");
            return gameState;
        }
        else {
            logMsg("Card not added :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    void takeScreenshot(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_screenshot);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("success")) {
            logMsg("Screenshot taken Successfully!");
        }
        else {
            logMsg("Screenshot not taken :(");
            logMsg(response["error"]["message"].get<std::string>());
        }
    }

    json setValues(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_set);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Values set Successfully!");
            return gameState;
        }
        else {
            logMsg("Values not set :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json getGameState() {
        auto method = to_string<BalatrobotMethod>(bm_gamestate);
        logMsg(method);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Game state retrieved Successfully!");
            return gameState;
        }
        else {
            logMsg("Game state not retrieved :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json saveGame(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_save);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json result = response["result"].get<json>();
            logMsg("Game saved Successfully!");
            return result;
        }
        else {
            logMsg("Game not saved :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json loadGame(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_load);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json result = response["result"].get<json>();
            logMsg("Game loaded Successfully!");
            return result;
        }
        else {
            logMsg("Game not loaded :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json skipBlind() {
        auto method = to_string<BalatrobotMethod>(bm_skip);
        logMsg(method);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Blind skipped Successfully!");
            return gameState;
        }
        else {
            logMsg("Blind not skipped :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json buyCard(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_buy);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Card bought Successfully!");
            return gameState;
        }
        else {
            logMsg("Card not bought :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json selectFromPack(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_pack);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Pack selection handled Successfully!");
            return gameState;
        }
        else {
            logMsg("Pack selection failed :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json sellCard(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_sell);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Card sold Successfully!");
            return gameState;
        }
        else {
            logMsg("Card not sold :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json rerollShop() {
        auto method = to_string<BalatrobotMethod>(bm_reroll);
        logMsg(method);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Shop rerolled Successfully!");
            return gameState;
        }
        else {
            logMsg("Shop not rerolled :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json cashOut() {
        auto method = to_string<BalatrobotMethod>(bm_cash_out);
        logMsg(method);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Cashed out Successfully!");
            return gameState;
        }
        else {
            logMsg("Cash out failed :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }

    json nextRound() {
        auto method = to_string<BalatrobotMethod>(bm_next_round);
        logMsg(method);
        json response = session.request(method);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            logMsg("Next round reached Successfully!");
            return gameState;
        }
        else {
            logMsg("Next round not reached :(");
            logMsg(response["error"]["message"].get<std::string>());
            json empty = {};
            return empty;
        }
    }
};