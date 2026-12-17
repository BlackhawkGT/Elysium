#ifndef MML2_STAGE_1C_SPAWNS_H
#define MML2_STAGE_1C_SPAWNS_H
#include "entity_spawn.h"
typedef struct Stage1CEventPart7Entities {
    EntitySpawn tron;
    EntitySpawn teisel;
    EntitySpawn sulphurBottomVent;
} Stage1CEventPart7Entities;
typedef struct Stage1CEventPart4Entities {
    EntitySpawn weatherParticles;
    EntitySpawn sera;
    EntitySpawn geetzHumanForm;
} Stage1CEventPart4Entities;
extern Stage1CEventPart7Entities g_stage1CEventPart7Entities;
extern Stage1CEventPart4Entities g_stage1CEventPart4Entities;
#endif
