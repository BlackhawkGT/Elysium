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
