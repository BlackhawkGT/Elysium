#include "entity_pool_updates.h"
#include "miitan_callbacks.h"
#include "state_tables.h"

void Miitan_Init(Model *self);

/* 0x800FB780 in DAT/ST36T.BIN */
ModelFunc g_miitanStates[] = {
    Miitan_Init,
    Miitan_RunStep,
    Miitan_Explode,
};

void Miitan_ChasePlayer(Model *self);
void Miitan_FlashAndSelfDestruct(Model *self);

/* 0x800FB4E4 in DAT/ST26T.BIN */
ModelFunc g_miitanHuntSteps[] = {
    Miitan_Stop, Miitan_LookAround, Miitan_ChasePlayer, Miitan_FlashAndSelfDestruct, Miitan_ReturnToHoverHeight,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_miitan_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST26T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST3501T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST35T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST35T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST36T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST36T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST38T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST38T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST4DT.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST4ET.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST4FT.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST50T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST50T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {"DAT/ST55T.BIN", (void *)&g_miitanHuntSteps, sizeof(g_miitanHuntSteps)},
    {"DAT/ST55T.BIN", (void *)&g_miitanStates, sizeof(g_miitanStates)},
    {0},
};
