#ifndef MML2_RIMBLEMENJI_TABLES_H
#define MML2_RIMBLEMENJI_TABLES_H

#include "flag_names.h"
#include "player_struct.h"
#include "state_tables.h"

extern ActorFunc g_rimblemenjiSteps[];
extern ActorFunc g_rimblemenjiWanderSteps[];
uint32_t CheckPlayerFellBelowHeightAndFreeze(Player *self, int height);

#define RIMBLEMENJI_UNIT_CREATED 0x4
#define RIMBLEMENJI_PLAYER_PAST_EDGE 0x4000
#define RIMBLEMENJI_EDGE_ATTACK 0x8000
#define RIMBLEMENJI_AT_ARENA_EDGE 0x10000
#define RIMBLEMENJI_HAS_THROWN 0x40000
#define RIMBLEMENJI_REGENERATING 0x80000

#endif
