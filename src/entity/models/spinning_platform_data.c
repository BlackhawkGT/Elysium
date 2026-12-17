#include "spinning_platform.h"
#include "state_tables.h"
#include "game_records.h"
#include "scalar_types.h"

/* 0x80107EE0 in DAT/ST12T.BIN */
ModelFunc g_spinningPlatformStates[] = {
    SpinningPlatform_Init,
    SpinningPlatform_RunSlidingStep,
    SpinningPlatform_RunSpinningStep,
};

/* 0x80107F40 in DAT/ST12T.BIN */
SpinningPlatformAnchor g_spinningPlatformAnchors[4] = {
    { 896, 0, 384, 1024 },
    { -896, 0, 384, 0 },
    { -896, 0, -1408, 3072 },
    { 896, 0, -1408, 2048 },
};

/* 0x80107F6C in DAT/ST12T.BIN */
uint8_t g_spinningPlatformVariant1Models[4] = { 1, 1, 1, 1 };

/* 0x80107F34 in DAT/ST12T.BIN */
CollisionShape g_spinningPlatformVariant1CollisionShape = { -128, 128, -128, 0, -128, 128 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_spinning_platform_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformAnchors, sizeof(g_spinningPlatformAnchors)},
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformStates, sizeof(g_spinningPlatformStates)},
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformVariant1CollisionShape, sizeof(g_spinningPlatformVariant1CollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformVariant1Models, sizeof(g_spinningPlatformVariant1Models)},
    {"DAT/ST13T.BIN", (void *)&g_spinningPlatformStates, sizeof(g_spinningPlatformStates)},
    {"DAT/ST14T.BIN", (void *)&g_spinningPlatformAnchors, sizeof(g_spinningPlatformAnchors)},
    {"DAT/ST14T.BIN", (void *)&g_spinningPlatformVariant1CollisionShape, sizeof(g_spinningPlatformVariant1CollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_spinningPlatformVariant1Models, sizeof(g_spinningPlatformVariant1Models)},
    {"DAT/ST43T.BIN", (void *)&g_spinningPlatformAnchors, sizeof(g_spinningPlatformAnchors)},
    {"DAT/ST43T.BIN", (void *)&g_spinningPlatformVariant1CollisionShape, sizeof(g_spinningPlatformVariant1CollisionShape)},
    {"DAT/ST43T.BIN", (void *)&g_spinningPlatformVariant1Models, sizeof(g_spinningPlatformVariant1Models)},
    {0},
};
