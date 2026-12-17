#ifndef MML2_PLAYER_INPUT_VIEWS_H
#define MML2_PLAYER_INPUT_VIEWS_H

#include "player_struct.h"

typedef union PlayerInputData {
    Player object;
    struct {
        uint8_t _00[8];
        uint16_t stateAndAction;
    } state;
    struct {
        uint8_t _00[offsetof(Player, buttonsHeld)];
        uint16_t buttons[3];
    } controller;
} PlayerInputData;

#define PLAYER_INPUT_DATA(player) ((PlayerInputData *)(player))

#endif
