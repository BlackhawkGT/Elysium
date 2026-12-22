#include "scalar_types.h"
#include "state_tables.h"
#include "texture_animation_callbacks.h"

/* 0x800F6268 in DAT/ST03T.BIN */
uint16_t g_vramTextureFrameSequence[6] = {
    0x1000, 0x1001, 0x1002, 0x1003, 0x1002, 0x1001,
};

/* 0x800EF95C */
Stage00TextureMove g_stage00TextureMoves[6] = {
    { 30, 32, 128, 1, 0, 0, 224, 0 },   { 30, 32, 128, 1, 32, 0, 224, 32 }, { 30, 32, 128, 1, 64, 0, 224, 64 },
    { 30, 32, 128, 1, 96, 0, 224, 96 }, { 30, 32, 128, 0, 128, 0, 192, 0 }, { 30, 32, 128, 0, 160, 0, 192, 32 },
};
