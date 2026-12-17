#include "game_globals.h"
#include "state_tables.h"
#include "scalar_types.h"

void NinoGunCrewman_JumpOutSmoking(Actor *self);
void NinoGunCrewman_RunFromPlayer(Actor *self);
void NinoGunCrewman_TurnAwayFromWall(Actor *self);
void NinoGunCrewman_Fall(Actor *self);
void NinoGunCrewman_KnockedDown(Actor *self);
void NinoGunCrewman_SlideAfterThrow(Actor *self);
void NinoGunCrewman_GetUp(Actor *self);

/* 0x80104AC4 in DAT/ST15T.BIN */
ActorFunc g_ninoGunCrewmanSteps[] = {
    NinoGunCrewman_JumpOutSmoking, NinoGunCrewman_RunFromPlayer, NinoGunCrewman_TurnAwayFromWall,
    NinoGunCrewman_Fall,           NinoGunCrewman_KnockedDown,   NinoGunCrewman_SlideAfterThrow,
    NinoGunCrewman_GetUp,
};

/* 0x80104AE0 in DAT/ST15T.BIN */
uint8_t g_unusedNinoGunCrewmanWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x80104A70 in DAT/ST15T.BIN */
CollisionShape g_ninoGunCrewmanCollisionShape = {
    -32, 32, -180, 0, -32, 32,
};

/* 0x80104A7C in DAT/ST15T.BIN */
CollisionCylinder g_ninoGunCrewmanExtraCollisionShapes[5] = {
    { 0, 0, 0, 64, -160, 64 },   { 1696, -2176, 1664, 0, 1696, 2176 }, { 0, 2048, 0, -2112, 0, -2560 },
    { 0, 2048, 0, -2112, 0, 0 }, { 0, 2048, 0, -2112, 0, 2560 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_nino_gun_crewman_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoGunCrewmanCollisionShape, sizeof(g_ninoGunCrewmanCollisionShape)},
    {"DAT/ST15T.BIN", (void *)&g_ninoGunCrewmanExtraCollisionShapes, sizeof(g_ninoGunCrewmanExtraCollisionShapes)},
    {"DAT/ST15T.BIN", (void *)&g_ninoGunCrewmanSteps, sizeof(g_ninoGunCrewmanSteps)},
    {"DAT/ST15T.BIN", (void *)&g_unusedNinoGunCrewmanWanderTimes, sizeof(g_unusedNinoGunCrewmanWanderTimes)},
    {"DAT/ST16T.BIN", (void *)&g_ninoGunCrewmanCollisionShape, sizeof(g_ninoGunCrewmanCollisionShape)},
    {"DAT/ST16T.BIN", (void *)&g_ninoGunCrewmanExtraCollisionShapes, sizeof(g_ninoGunCrewmanExtraCollisionShapes)},
    {"DAT/ST16T.BIN", (void *)&g_ninoGunCrewmanSteps, sizeof(g_ninoGunCrewmanSteps)},
    {"DAT/ST16T.BIN", (void *)&g_unusedNinoGunCrewmanWanderTimes, sizeof(g_unusedNinoGunCrewmanWanderTimes)},
    {0},
};
