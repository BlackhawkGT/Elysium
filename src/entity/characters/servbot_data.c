#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "servbot_cutscene.h"
#include "servbot_ending.h"
#include "state_tables.h"

/* 0x800F0D60 */
CollisionCylinder g_servbotThrowerExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x800FD540 */
PaddedShortVector g_servbotPerchSpots[2] = {
    { -128, 43, 576, 0 },
    { 0, 320, 576, 0 },
};

extern uint8_t g_servbotTwoWayTurnChoices[];
extern uint8_t g_servbotThreeWayTurnChoices[];

/* 0x800F4594 in DAT/ST24T.BIN and DAT/ST3BT.BIN */
uint8_t *g_servbotTurnChoices[8] = {
    0, g_servbotTwoWayTurnChoices, g_servbotThreeWayTurnChoices, 0,
    0, g_servbotTwoWayTurnChoices, g_servbotThreeWayTurnChoices, 0,
};

/* 0x800F0D8C */
uint16_t g_servbotThrowCries[4] = {
    0x233,
    0x234,
    0x235,
    0,
};

/* 0x800F1EDC */
CollisionShape g_servbotEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1EE8 */
CollisionCylinder g_servbotEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F9394 in DAT/ST2901T.BIN */
CollisionCylinder g_servbotCommonExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

void Servbot_WalkRoute(Actor *self);
void Servbot_RunIdleBehavior(Actor *self);
void Servbot_TalkToPlayer(Actor *self);
void Servbot_WatchPlayer(Actor *self);
void Servbot_CollapseOnBack(Actor *self);
void Servbot_FallBackward(Actor *self);
void Servbot_GetUpFromBack(Actor *self);
void Servbot_FallForward(Actor *self);
void Servbot_GetUpFromFront(Actor *self);
void Servbot_FallOffLedge(Actor *self);
void Servbot_FallAfterBump(Actor *self);

/* 0x800F44CC in DAT/ST24T.BIN */
ActorFunc g_servbotSteps[] = {
    Servbot_WalkRoute,   Servbot_RunIdleBehavior, Servbot_TalkToPlayer, Servbot_WatchPlayer,
    DoNothing,           Servbot_CollapseOnBack,  Servbot_FallBackward, Servbot_GetUpFromBack,
    Servbot_FallForward, Servbot_GetUpFromFront,  Servbot_FallOffLedge, Servbot_FallAfterBump,
};

void Servbot_Cutscene_Variant0Script(Actor *self, EventScene *scene);

/* 0x800F1F40 */
ActorSceneFunc g_servbotEndingSteps[] = {
    Servbot_Ending_PaceBackAndForth,
    Servbot_Ending_StandThenWalk,
    Servbot_Ending_TalkThenWalk,
};

/* 0x801067B0 */
ActorSceneFunc g_servbotCutsceneScripts[] = {
    Servbot_Cutscene_Variant0Script,
    Servbot_Cutscene_Variant1Script,
};

/* 0x800F44A8 in DAT/ST24T.BIN */
CollisionCylinder g_servbotSmallExtraShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x800F44B4 in DAT/ST24T.BIN */
CollisionCylinder g_servbotLargeExtraShapes[1] = {
    { 0, 0, 0, 128, -128, 128 },
};
