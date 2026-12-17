#include "effect_functions.h"
#include "entity_callback_tables.h"
#include "game_functions.h"
#include "state_tables.h"

void RuinsItemInHand_Init(Model *self);
void RuinsItemInHand_FollowHand(Model *self);

/* 0x800F988C */
ModelFunc g_ruinsItemInHandStates[] = {
    RuinsItemInHand_Init,
    RuinsItemInHand_FollowHand,
    RemoveModelState,
};
