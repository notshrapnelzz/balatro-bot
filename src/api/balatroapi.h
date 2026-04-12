#pragma once
#include "../../include/nlohmann/json.hpp"
#include "../../include/magic_enum/magic_enum.hpp"
#include <string>
#include <optional>
#include <curl/curl.h>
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
                logMsg("Sab Changa si");
            }
            else {
                logMsg("Sab Changa si nahi :(");
            }
        }
        else {
            logMsg("Sab Changa si nahi :(");
        }
    }

    json startNewRun(json params_json) {
        auto method = to_string<BalatrobotMethod>(bm_start);
        logMsg(method);
        auto params = make_optional(params_json);
        json response = session.request(method, params);
        if(response.contains("result")) {
            json gameState = response["result"].get<json>();
            return gameState;
        }
        else {
            logMsg(response["error"]["message"].get<std::string>());
            logMsg("Run Maa Chudara Jii Yaha");
            json empty = {};
            return empty;
        }
    }
};