#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F6268 in DAT/ST03T.BIN */
uint16_t g_vramTextureFrameSequence[6] = {
    0x1000, 0x1001, 0x1002, 0x1003, 0x1002, 0x1001,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_render_texture_animation_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_vramTextureFrameSequence, sizeof(g_vramTextureFrameSequence)},
    {"DAT/ST1F01T.BIN", (void *)&g_vramTextureFrameSequence, sizeof(g_vramTextureFrameSequence)},
    {"DAT/ST1F02T.BIN", (void *)&g_vramTextureFrameSequence, sizeof(g_vramTextureFrameSequence)},
    {"DAT/ST1FT.BIN", (void *)&g_vramTextureFrameSequence, sizeof(g_vramTextureFrameSequence)},
    {"DAT/ST22T.BIN", (void *)&g_vramTextureFrameSequence, sizeof(g_vramTextureFrameSequence)},
    {"DAT/ST23T.BIN", (void *)&g_vramTextureFrameSequence, sizeof(g_vramTextureFrameSequence)},
    {0},
};
