#include "scalar_types.h"

extern uint8_t g_servbotTwoWayTurnChoices[];
extern uint8_t g_servbotThreeWayTurnChoices[];

/* 0x800F4594 in DAT/ST24T.BIN and DAT/ST3BT.BIN */
uint8_t *g_servbotTurnChoices[8] = {
    0, g_servbotTwoWayTurnChoices, g_servbotThreeWayTurnChoices, 0,
    0, g_servbotTwoWayTurnChoices, g_servbotThreeWayTurnChoices, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_2_data[] = {
    {"DAT/ST24T.BIN", (void *)&g_servbotTurnChoices, sizeof(g_servbotTurnChoices)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotTurnChoices, sizeof(g_servbotTurnChoices)},
    {0},
};
