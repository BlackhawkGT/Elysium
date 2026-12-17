#include "entity_variant_dispatch.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "effect_functions.h"
#include "sera_missile_glow_work.h"

void KimotomaCProps_RunLiftableSteps(Model *self);

/* 0x800F3E90 */
ModelFunc g_kimotomaCPropsVariants[] = {
    DoNothing,
    DoNothing,
    KimotomaCProps_RunLiftableSteps,
};

void BlitzkriegThrownGoods_Init(Model *self);
void BlitzkriegThrownGoods_PuffAndRemove(Model *self);
void BlitzkriegShockwave_Init(Model *self);
void BlitzkriegShockwave_InitShortWave(Model *self);
void BlitzkriegShockwave_InitLongWave(Model *self);
void BlitzkriegShockwave_PlayLongWave(Model *self);

/* 0x80101408 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegThrownGoodsTumbleStates[] = {
    BlitzkriegThrownGoods_Init,
    BlitzkriegThrownGoods_TumbleAndBounce,
    BlitzkriegThrownGoods_PuffAndRemove,
};

/* 0x80101434 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegShockwaveSpawnerStates[] = {
    BlitzkriegShockwave_Init,
    BlitzkriegShockwave_RunVariant,
    RemoveModelState,
};

/* 0x80101440 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegShockwaveShortWaveStates[] = {
    BlitzkriegShockwave_InitShortWave,
    BlitzkriegShockwave_PlayShortWave,
    RemoveModelState,
};

/* 0x8010144C in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegShockwaveLongWaveStates[] = {
    BlitzkriegShockwave_InitLongWave,
    BlitzkriegShockwave_PlayLongWave,
    RemoveModelState,
};

void BlitzkriegThrownGoods_StartWithRandomAngle(Model *self);
void BlitzkriegThrownGoods_SpinAndDrawRing(Model *self);
void BlitzkriegThrownGoods_RingPuffAndRemove(Model *self);

/* 0x80101414 in DAT/ST3C01T.BIN */
ModelFunc g_blitzkriegThrownGoodsSpinningRingStates[] = {
    BlitzkriegThrownGoods_StartWithRandomAngle,
    BlitzkriegThrownGoods_SpinAndDrawRing,
    BlitzkriegThrownGoods_RingPuffAndRemove,
};

/* 0x80101420 in DAT/ST3C01T.BIN */
/* The functions in the second list take other parameter types, so that list is declared as Handler. */
ModelFunc *g_blitzkriegThrownGoodsStates[] = {
    g_blitzkriegThrownGoodsTumbleStates,
    (ModelFunc *)g_blitzkriegThrownGoodsSpinningRingStates,
};

/* 0x80101458 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
ModelFunc *g_blitzkriegShockwaveStatesByKind[3] = {
    g_blitzkriegShockwaveSpawnerStates,
    g_blitzkriegShockwaveShortWaveStates,
    g_blitzkriegShockwaveLongWaveStates,
};

void SeraMissileGlow_InitGlowParticles(Model *self, SeraMissileGlowWork *data);
void SeraMissileGlow_UpdateGlow(Model *self, SeraMissileGlowWork *data);

/* 0x80101244 */
SeraMissileGlowFunc g_seraMissileGlowStates[] = {
    SeraMissileGlow_InitGlowParticles,
    SeraMissileGlow_UpdateGlow,
};

/* 0x8010180C */
int16_t *g_blitzkriegShockwaveData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_blitzkrieg_shockwave_data[] = {
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaCPropsVariants, sizeof(g_kimotomaCPropsVariants)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegShockwaveData, sizeof(g_blitzkriegShockwaveData)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegShockwaveLongWaveStates, sizeof(g_blitzkriegShockwaveLongWaveStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegShockwaveShortWaveStates, sizeof(g_blitzkriegShockwaveShortWaveStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegShockwaveSpawnerStates, sizeof(g_blitzkriegShockwaveSpawnerStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegShockwaveStatesByKind, sizeof(g_blitzkriegShockwaveStatesByKind)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegThrownGoodsSpinningRingStates, sizeof(g_blitzkriegThrownGoodsSpinningRingStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegThrownGoodsStates, sizeof(g_blitzkriegThrownGoodsStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegThrownGoodsTumbleStates, sizeof(g_blitzkriegThrownGoodsTumbleStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegShockwaveData, sizeof(g_blitzkriegShockwaveData)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegShockwaveLongWaveStates, sizeof(g_blitzkriegShockwaveLongWaveStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegShockwaveShortWaveStates, sizeof(g_blitzkriegShockwaveShortWaveStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegShockwaveSpawnerStates, sizeof(g_blitzkriegShockwaveSpawnerStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegShockwaveStatesByKind, sizeof(g_blitzkriegShockwaveStatesByKind)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegThrownGoodsSpinningRingStates, sizeof(g_blitzkriegThrownGoodsSpinningRingStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegThrownGoodsStates, sizeof(g_blitzkriegThrownGoodsStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegThrownGoodsTumbleStates, sizeof(g_blitzkriegThrownGoodsTumbleStates)},
    {"DAT/ST5CT.BIN", (void *)&g_seraMissileGlowStates, sizeof(g_seraMissileGlowStates)},
    {0},
};
