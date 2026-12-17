#include "state_tables.h"
#include "sukaritt_callbacks.h"
#include "scalar_types.h"

void Sukaritt_Wander(Actor *self);
void Sukaritt_FollowPlayer(Actor *self);
void Sukaritt_ChasePickup(Actor *self);
void Sukaritt_BounceOffWall(Actor *self);
void Sukaritt_GetBackUp(Actor *self);
void Sukaritt_Fall(Actor *self);
void Sukaritt_KnockedFlying(Actor *self);

/* 0x800FE730 in DAT/ST2DT.BIN */
ActorFunc g_sukarittRoamSteps[] = {
    Sukaritt_Wander, Sukaritt_FollowPlayer,  Sukaritt_ChasePickup,   Sukaritt_BounceOffWall, Sukaritt_GetBackUp,
    Sukaritt_Fall,   Sukaritt_KnockedFlying, Sukaritt_KnockedFlying, Sukaritt_KnockedFlying,
};

void Sukaritt_Carried(Actor *self);
void Sukaritt_FallAfterThrow(Actor *self);

/* 0x800FE7B4 in DAT/ST2DT.BIN */
ActorFunc g_sukarittCarriedSteps[] = {
    Sukaritt_Carried,
    Sukaritt_FallAfterThrow,
};

void Sukaritt_Init(Actor *self);
void Sukaritt_Roam(Actor *self);
void Sukaritt_RunCarriedSteps(Actor *self);
void Sukaritt_ExplodeAndDropPickups(Actor *self);
void Sukaritt_RemoveActorState(Actor *self);

/* 0x800FE71C in DAT/ST2DT.BIN */
ActorFunc g_sukarittStates[] = {
    Sukaritt_Init, Sukaritt_Roam, Sukaritt_RunCarriedSteps, Sukaritt_ExplodeAndDropPickups, Sukaritt_RemoveActorState,
};

/* 0x800FE704 in DAT/ST2DT.BIN */
CollisionShape g_sukarittCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800FE710 in DAT/ST2DT.BIN */
CollisionCylinder g_sukarittExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800FE754 in DAT/ST2DT.BIN */
int16_t g_sukarittEscapeTurns[16] = {
    0, 2560, 1536, 2048, 3584, 3072, -1, 2560, 512, -1, 1024, 1536, 0, 3584, 512, 0,
};

/* 0x800FE774 in DAT/ST2DT.BIN */
int16_t g_sukarittLookSpots[16] = {
    -8160, -4160, 8160, -4160, -8160, 4160, 8160, 4160, -2160, -2160, 2160, -2160, -2160, 2160, 2160, 2160,
};

/* 0x800FE794 */
int16_t g_unusedSukarittThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_sukaritt_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_sukarittCarriedSteps, sizeof(g_sukarittCarriedSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_sukarittCollisionShape, sizeof(g_sukarittCollisionShape)},
    {"DAT/ST2DT.BIN", (void *)&g_sukarittEscapeTurns, sizeof(g_sukarittEscapeTurns)},
    {"DAT/ST2DT.BIN", (void *)&g_sukarittExtraCollisionShapes, sizeof(g_sukarittExtraCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_sukarittLookSpots, sizeof(g_sukarittLookSpots)},
    {"DAT/ST2DT.BIN", (void *)&g_sukarittRoamSteps, sizeof(g_sukarittRoamSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_sukarittStates, sizeof(g_sukarittStates)},
    {"DAT/ST2DT.BIN", (void *)&g_unusedSukarittThrowData, sizeof(g_unusedSukarittThrowData)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittCarriedSteps, sizeof(g_sukarittCarriedSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittCollisionShape, sizeof(g_sukarittCollisionShape)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittEscapeTurns, sizeof(g_sukarittEscapeTurns)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittExtraCollisionShapes, sizeof(g_sukarittExtraCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittLookSpots, sizeof(g_sukarittLookSpots)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittRoamSteps, sizeof(g_sukarittRoamSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_sukarittStates, sizeof(g_sukarittStates)},
    {"DAT/ST2ET.BIN", (void *)&g_unusedSukarittThrowData, sizeof(g_unusedSukarittThrowData)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittCarriedSteps, sizeof(g_sukarittCarriedSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittCollisionShape, sizeof(g_sukarittCollisionShape)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittEscapeTurns, sizeof(g_sukarittEscapeTurns)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittExtraCollisionShapes, sizeof(g_sukarittExtraCollisionShapes)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittLookSpots, sizeof(g_sukarittLookSpots)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittRoamSteps, sizeof(g_sukarittRoamSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_sukarittStates, sizeof(g_sukarittStates)},
    {"DAT/ST4FT.BIN", (void *)&g_unusedSukarittThrowData, sizeof(g_unusedSukarittThrowData)},
    {0},
};
