#include "handler_tables.h"
#include "midosu_state_steps.h"
#include "state_tables.h"

void Midosu_Init(Actor *self);
void Midosu_RunSwimSteps(Actor *self);
void Midosu_RunLastSurvivorSteps(Actor *self);
void Midosu_RunFloorSteps(Actor *self);
void Midosu_CirclePlayer(Actor *self);
void Midosu_LungeAtPlayer(Actor *self);
void Midosu_FireShot(Actor *self);
void Midosu_CircleNumbedPlayer(Actor *self);
void Midosu_Flinch(Actor *self);
void Midosu_SpinAwayFromWall(Actor *self);
void Midosu_CirclePlayerAndSpawnHoverers(Actor *self);
void Midosu_SpinTowardPlayerAndCharge(Actor *self);
void Midosu_FireShotBurst(Actor *self);
void Midosu_SpinAwayFromWallFast(Actor *self);
void Midosu_NinoRuinsIntro_CircleAndGlow(Actor *self, EventScene *scene);
void Midosu_Variant2_PulseGlowOnCue2(Actor *self, EventScene *scene);

/* 0x800FC460 in DAT/ST37T.BIN */
ActorFunc g_midosuStates[] = {
    Midosu_Init, Midosu_RunSwimSteps, Midosu_RunLastSurvivorSteps, Midosu_RunFloorSteps, Midosu_DieAndDropPickups,
};

/* 0x800FC474 in DAT/ST37T.BIN */
ActorFunc g_midosuSwimSteps[] = {
    Midosu_CirclePlayer,       Midosu_LungeAtPlayer, Midosu_FireShot,
    Midosu_CircleNumbedPlayer, Midosu_Flinch,        Midosu_SpinAwayFromWall,
};

/* 0x800FC48C in DAT/ST37T.BIN */
ActorFunc g_midosuLastSurvivorSteps[] = {
    Midosu_CirclePlayerAndSpawnHoverers,
    Midosu_SpinTowardPlayerAndCharge,
    Midosu_FireShotBurst,
    Midosu_SpinAwayFromWallFast,
};

/* 0x800FC500 */
ActorSceneFunc g_midosuCutscenes[] = {
    Midosu_NinoRuinsIntro_CircleAndGlow,
    Midosu_Variant2_PulseGlowOnCue2,
};

void Midosu_WaitOnFloor(Actor *self);
void Midosu_LobShotsFromFloor(Actor *self);
void Midosu_FlinchOnFloor(Actor *self);
void Midosu_InitFacingPlayer(Actor *self);
void Midosu_HoverFacingPlayer(Actor *self);
void Midosu_Variant1_Explode(Actor *self);

/* 0x800FC49C in DAT/ST37T.BIN */
ActorFunc g_midosuFloorSteps[] = {
    Midosu_WaitOnFloor,
    Midosu_LobShotsFromFloor,
    Midosu_FlinchOnFloor,
};

/* JP 0x800FC4A8; US 0x800FC63C in DAT/ST37T.BIN */
int16_t g_unusedMidosuThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800FC4D4 in DAT/ST37T.BIN */
ActorFunc g_midosuVariant1States[] = {
    Midosu_InitFacingPlayer,
    Midosu_HoverFacingPlayer,
    Midosu_Variant1_Explode,
};

/* JP 0x800FC4E0; US 0x800FC674 in DAT/ST37T.BIN */
int16_t g_unusedMidosuVariant1ThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};
