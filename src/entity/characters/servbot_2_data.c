#include "scalar_types.h"

extern uint8_t g_servbotTwoWayTurnChoices[];
extern uint8_t g_servbotThreeWayTurnChoices[];

/* 0x800F4594 in DAT/ST24T.BIN and DAT/ST3BT.BIN */
uint8_t *g_servbotTurnChoices[8] = {
    0, g_servbotTwoWayTurnChoices, g_servbotThreeWayTurnChoices, 0,
    0, g_servbotTwoWayTurnChoices, g_servbotThreeWayTurnChoices, 0,
};
