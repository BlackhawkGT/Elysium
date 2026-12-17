#include "townsperson_data.h"
#include "state_tables.h"
#include "townsperson_yosyonke_a_update.h"

/* 0x800EE29C in DAT/ST1AT.BIN */
uint8_t g_routeTwoWayTurnChoices[8] = {
    4, 1, 4, 1, 4, 4, 4, 1,
};

/* 0x800EE2A4 in DAT/ST1AT.BIN */
uint8_t g_routeThreeWayTurnChoices[8] = {
    1, 2, 3, 2, 1, 2, 3, 2,
};

/* 0x800EE2AC in DAT/ST1AT.BIN */
uint8_t *g_routeTurnChoices[8] = {
    0, g_routeTwoWayTurnChoices, g_routeThreeWayTurnChoices, 0,
    0, g_routeTwoWayTurnChoices, g_routeThreeWayTurnChoices, 0,
};

void Townsperson_YosyonkeVariant1_Init(Actor *self);
void Townsperson_YosyonkeVariant1_RunFollowerSteps(Actor *self);
void Townsperson_YosyonkeAVariant2_RunStepsAndTalk(Actor *self);

/* 0x800F2ADC in DAT/ST08T.BIN; DAT/ST09T.BIN has a copy. */
ActorFunc g_townspersonYosyonkeVariant1States[] = {
    Townsperson_YosyonkeVariant1_Init,
    Townsperson_YosyonkeVariant1_RunFollowerSteps,
};

/* 0x800F49C4 in DAT/ST08T.BIN */
ActorFunc g_townspersonYosyonkeAVariant2States[] = {
    Townsperson_YosyonkeAVariant2_Init,
    Townsperson_YosyonkeAVariant2_RunStepsAndTalk,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_townsperson_3_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST00T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST00T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST08T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST08T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST08T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonYosyonkeAVariant2States, sizeof(g_townspersonYosyonkeAVariant2States)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonYosyonkeVariant1States, sizeof(g_townspersonYosyonkeVariant1States)},
    {"DAT/ST09T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST09T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST09T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonYosyonkeVariant1States, sizeof(g_townspersonYosyonkeVariant1States)},
    {"DAT/ST0AT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST0AT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST0AT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST0BT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST0BT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST0BT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST0CT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST0CT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST0CT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST0DT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST0DT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST0DT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1703T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1703T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1703T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1704T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1704T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1704T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1706T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1706T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1706T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST17T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST17T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST17T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1902T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1902T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1902T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST19T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST19T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST19T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1A01T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1A01T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1A01T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1AT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1AT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1AT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1B01T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1B01T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1B01T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1BT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1BT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1BT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1F01T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1F01T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1F01T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1F02T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1F02T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1F02T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST1FT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST1FT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST1FT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST20T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST20T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST20T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST24T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST24T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST24T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST2502T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST2502T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST2502T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST25T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST25T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST25T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST2901T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST2901T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST2901T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST29T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST29T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST29T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST2AT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST2AT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST2AT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST2CT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST2CT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST2CT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST3BT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST3BT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST3BT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST3C01T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST3C01T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST3C01T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST3CT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST3CT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST3CT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST3DT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST3DT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST3DT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST3ET.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST3ET.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST3ET.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST3FT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST3FT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST3FT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST40T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST40T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST40T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST47T.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST47T.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST47T.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {"DAT/ST4AT.BIN", (void *)&g_routeThreeWayTurnChoices, sizeof(g_routeThreeWayTurnChoices)},
    {"DAT/ST4AT.BIN", (void *)&g_routeTurnChoices, sizeof(g_routeTurnChoices)},
    {"DAT/ST4AT.BIN", (void *)&g_routeTwoWayTurnChoices, sizeof(g_routeTwoWayTurnChoices)},
    {0},
};
