#ifndef MML2_ICEFIELD_C_AREA_SPAWNS_H
#define MML2_ICEFIELD_C_AREA_SPAWNS_H

#include "entity_spawn.h"
#include "game_globals.h"
#include "stage_event_state.h"

typedef struct IcefieldCArea0Spawns {
    EntitySpawn mammoos[3];
    EntitySpawn horokkoSpawners[6];
    EntitySpawn lateHorokkoSpawners[6];
    EntitySpawn flickeringBarrier[1];
    EntitySpawn mammooSpawner[1];
    EntitySpawn snowstormOverlay[1];
    EntitySpawn otherEntities[4];
    EntitySpawn messageTrigger[1];
    EntitySpawn area1MessageTrigger[1];
} IcefieldCArea0Spawns;

extern IcefieldCArea0Spawns g_icefieldCArea0Spawns;
#define g_icefieldCMammoos (g_icefieldCArea0Spawns.mammoos)
#define g_icefieldCHorokkoSpawners (g_icefieldCArea0Spawns.horokkoSpawners)
#define g_icefieldCLateHorokkoSpawners (g_icefieldCArea0Spawns.lateHorokkoSpawners)
#define g_icefieldCArea0FlickeringBarrier (g_icefieldCArea0Spawns.flickeringBarrier)
#define g_icefieldCArea0MammooSpawner (g_icefieldCArea0Spawns.mammooSpawner)
#define g_icefieldCSnowstormOverlay (g_icefieldCArea0Spawns.snowstormOverlay)
#define g_icefieldCArea0MessageTrigger (g_icefieldCArea0Spawns.messageTrigger)

void UpdateIcefieldC_Area0(StageEventState *event);

#endif
