#include "state_tables.h"

void UpdateGeetzHumanForm_AfterGeetzBattle_StandStill(Actor *self);

/* 0x800F2000 */
ActorFunc g_geetzHumanFormAfterGeetzBattleScripts[] = {
    UpdateGeetzHumanForm_AfterGeetzBattle_StandStill,
};
