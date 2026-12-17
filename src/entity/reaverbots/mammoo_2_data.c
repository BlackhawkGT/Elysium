#include "mammoo_charger_states.h"
#include "mammoo_variant4_steps.h"
#include "state_tables.h"

void Mammoo_Variant4_WaitAtHome(Actor *self);
void Mammoo_Variant4_StartRun(Actor *self);
void Mammoo_Variant4_CryThenRunHome(Actor *self);
void Mammoo_Variant4_RunHome(Actor *self);
void Mammoo_Variant4_TurnBackHome(Actor *self);
void Mammoo_Die(Actor *self);

/* 0x800FE6D4 in DAT/ST2DT.BIN */
ActorFunc g_mammooVariant4Steps[] = {
    Mammoo_Variant4_WaitAtHome,     Mammoo_Variant4_StartRun,
    Mammoo_Variant4_RunOut,         Mammoo_Variant4_TurnTowardHome,
    Mammoo_Variant4_CryThenRunHome, Mammoo_Variant4_RunHome,
    Mammoo_Variant4_TurnBackHome,   Mammoo_Die,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_mammoo_2_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_mammooVariant4Steps, sizeof(g_mammooVariant4Steps)},
    {"DAT/ST1DT.BIN", (void *)&g_mammooVariant4Steps, sizeof(g_mammooVariant4Steps)},
    {"DAT/ST2DT.BIN", (void *)&g_mammooVariant4Steps, sizeof(g_mammooVariant4Steps)},
    {"DAT/ST4FT.BIN", (void *)&g_mammooVariant4Steps, sizeof(g_mammooVariant4Steps)},
    {0},
};
