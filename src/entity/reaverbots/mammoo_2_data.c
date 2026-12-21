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
