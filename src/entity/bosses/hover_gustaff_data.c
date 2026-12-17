#include "barrell_scene.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "state_tables.h"
#include "hover_gustaff_placement.h"
#include "world_units.h"

void HoverGustaff_RemoveActorState(struct Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_Init(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_RunStep(Actor *self);
void HoverGustaff_ChooseNextMove(Actor *self);
void HoverGustaff_AdvanceOnPlayer(Actor *self);
void HoverGustaff_ReturnHome(Actor *self);
void HoverGustaff_FireGuns(Actor *self);
void HoverGustaff_SprayFlames(Actor *self);
void HoverGustaff_AttackWithLockOn(Actor *self);
void HoverGustaff_FireMissiles(Actor *self);
void HoverGustaff_StartDefeat(Actor *self);

/* 0x80100934 */
ActorFunc g_hoverGustaffSaulKadaRuinsBVariant1States[] = {
    HoverGustaff_SaulKadaRuinsB_Variant1_Init,
    HoverGustaff_SaulKadaRuinsB_Variant1_RunStep,
    RemoveActorState,
};

/* 0x80106C18 */
ActorFunc g_hoverGustaffSteps[] = {
    HoverGustaff_ChooseNextMove, HoverGustaff_AdvanceOnPlayer,  HoverGustaff_ReturnHome,   HoverGustaff_FireGuns,
    HoverGustaff_SprayFlames,    HoverGustaff_AttackWithLockOn, HoverGustaff_FireMissiles, DoNothing,
    HoverGustaff_StartDefeat,
};

void HoverGustaff_SaulKadaRuinsB_Variant2_Init(Actor *self);

/* 0x80100950 */
Handler g_hoverGustaffSaulKadaRuinsBVariant2States[] = {
    HoverGustaff_SaulKadaRuinsB_Variant2_Init,
    Barrell_RunVariant,
    HoverGustaff_RemoveActorState,
};

/* 0x80106BF8 */
HoverGustaffPlacementData g_hoverGustaffPlacementData = {
    { { WORLD_UNITS(512) }, { WORLD_UNITS(-320) }, { WORLD_UNITS(512) } }, { { 256, -256 }, { 256, 256 } }
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_hover_gustaff_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_hoverGustaffSaulKadaRuinsBVariant1States, sizeof(g_hoverGustaffSaulKadaRuinsBVariant1States)},
    {"DAT/ST27T.BIN", (void *)&g_hoverGustaffSaulKadaRuinsBVariant2States, sizeof(g_hoverGustaffSaulKadaRuinsBVariant2States)},
    {"DAT/ST28T.BIN", (void *)&g_hoverGustaffPlacementData, sizeof(g_hoverGustaffPlacementData)},
    {"DAT/ST28T.BIN", (void *)&g_hoverGustaffSteps, sizeof(g_hoverGustaffSteps)},
    {0},
};
