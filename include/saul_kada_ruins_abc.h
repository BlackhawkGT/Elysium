#ifndef MML2_SAUL_KADA_RUINS_ABC_H
#define MML2_SAUL_KADA_RUINS_ABC_H

#include "entity_spawn.h"
#include "position_spot.h"

extern EntitySpawn g_saulKadaRuinsAArea6TalkingNpc[];
extern EntitySpawn g_saulKadaRuinsBArea0RuinsDSideRespawners[];
extern EntitySpawn g_saulKadaRuinsBArea0Area1SideRespawners[];
extern EntitySpawn g_saulKadaRuinsBArea2Flames[2];
/* The code that reads this is linked into several files, and each of them defines its own table under this name. */
extern EntitySpawn g_saulKadaRuinsMessageTrigger[];
extern EntitySpawn g_saulKadaRuinsESaulKadaRuinsMessageTrigger[];
extern uint8_t g_saulKadaRuinsCSpotOrder[];
extern PositionSpot g_saulKadaRuinsCSpots[];

#endif
