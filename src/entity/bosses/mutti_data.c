#include "game_functions.h"
#include "mutti_gun_collision_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void Mutti_Init(Model *self);
void Mutti_RunVariant(Model *self);

/* 0x80107778 in DAT/ST1703T.BIN */
ModelFunc g_muttiStates[] = {
    Mutti_Init,
    Mutti_RunVariant,
    Mutti_ExplodeAndCrash,
};

/* 0x8010779C */
int16_t g_muttiBlastOffsets[16] = {
    256, 96, 128, 0, -256, -64, -128, 0, 256, 64, 128, 0, -256, -96, -128, 0,
};

/* 0x801077BC */
uint16_t g_muttiDamagedShipSmokePoints[2][4] = {
    { 512, 2048, 65488, 0 },
    { 512, 256, 65488, 0 },
};

void Mutti_WaitForNextPhase(Model *self);
void Mutti_FlyToSecondPosition(Model *self);
void Mutti_FlyToThirdPosition(Model *self);
void Mutti_SurgeThenBackAway(Model *self);
void Mutti_RockFromHit(Model *self);

/* 0x80107784 in DAT/ST1703T.BIN */
ModelFunc g_muttiActions[] = {
    Mutti_WaitForNextPhase,  Mutti_FlyToSecondPosition, Mutti_FlyToThirdPosition,
    Mutti_SurgeThenBackAway, Mutti_RockFromHit,
};

/* 0x80107798 */
uint8_t g_muttiBirdbotDropDelays[4] = {
    30,
    20,
    30,
    0,
};

/* 0x801077CC */
MuttiGunSpot g_muttiGunCollisionTables[6] = {
    { 104, 0, -192, -1024 }, { 104, 0, -32, -1024 }, { 104, 0, 128, -1024 },
    { -104, 0, -192, 1024 }, { -104, 0, -32, 1024 }, { -104, 0, 128, 1024 },
};
