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
