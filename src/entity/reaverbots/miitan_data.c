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
