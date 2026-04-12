#include "api/balatroapi.h"
#include "../schemas/gamestate.h"
#include <string>
#include <map>
#include <typeindex>
#include "../logger/logger.h"

void init_enums_prefix() {
    enums_prefix[std::type_index(typeid(BlindType))] = "BT_";
    enums_prefix[std::type_index(typeid(BlindStatus))] = "BS_";
    enums_prefix[std::type_index(typeid(Rank))] = "RK_";
    enums_prefix[std::type_index(typeid(Suit))] = "SU_";
    enums_prefix[std::type_index(typeid(Edition))] = "ED_";
    enums_prefix[std::type_index(typeid(Enhancement))] = "EN_";
    enums_prefix[std::type_index(typeid(CardSet))] = "CS_";
    enums_prefix[std::type_index(typeid(Seal))] = "SL_";
    enums_prefix[std::type_index(typeid(Deck))] = "DK_";
    enums_prefix[std::type_index(typeid(ErrorCode))] = "ER_";
    enums_prefix[std::type_index(typeid(PlanetKey))] = "";
    enums_prefix[std::type_index(typeid(TarotKey))] = "";
    enums_prefix[std::type_index(typeid(SpectralKey))] = "";
    enums_prefix[std::type_index(typeid(PlayingCardKey))] = "";
    enums_prefix[std::type_index(typeid(VoucherKey))] = "";
    enums_prefix[std::type_index(typeid(JokerKey))] = "";
    enums_prefix[std::type_index(typeid(Stake))] = "STK_";
    enums_prefix[std::type_index(typeid(State))] = "";
    enums_prefix[std::type_index(typeid(BalatrobotMethod))] = "bm_";
}

int main() {
    init_enums_prefix();
    BalatroAPI balatroApiClient;
    balatroApiClient.getHealth();
    GameState currentGameState;
    from_json(balatroApiClient.goToMenu(), currentGameState);
    json start_new_run_params_json = {
        {"deck", "RED"},
        {"stake", "WHITE"},
        {"seed", "SMHSMH"}
    };
    from_json(balatroApiClient.startNewRun(start_new_run_params_json), currentGameState);

    balatroApiClient.selectBlind();

    json play_hand_run_params_json = {
        {"cards", json::array({0})}
    };
    from_json(balatroApiClient.playHand(play_hand_run_params_json), currentGameState);
}