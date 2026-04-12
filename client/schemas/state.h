#pragma once
#include "common.h"

enum State {
    MENU,
    BLIND_SELECT,
    SELECTING_HAND,
    HAND_PLAYED,
    DRAW_TO_HAND,
    NEW_ROUND,
    ROUND_EVAL,
    SHOP,
    PLAY_TAROT,
    TAROT_PACK,
    PLANET_PACK,
    SPECTRAL_PACK,
    STANDARD_PACK,
    BUFFOON_PACK,
    GAME_OVER
};