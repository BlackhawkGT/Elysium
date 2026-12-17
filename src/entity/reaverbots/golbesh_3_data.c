#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107730 in DAT/ST12T.BIN */
uint8_t g_golbeshModeAnimations[4] = {
    0,
    6,
    1,
    0,
};

/* 0x80107734 in DAT/ST12T.BIN */
uint8_t g_golbeshModeStartFrames[4] = {
    29,
    7,
    4,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_golbesh_3_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST12T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshModeAnimations, sizeof(g_golbeshModeAnimations)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshModeStartFrames, sizeof(g_golbeshModeStartFrames)},
    {0},
};
