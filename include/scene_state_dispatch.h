#ifndef MML2_SCENE_STATE_DISPATCH_H
#define MML2_SCENE_STATE_DISPATCH_H

#include "entity_dispatch.h"
#include "entity_pool_updates.h"

extern UnitFunc g_attachedGlowStates[3];
extern UnitFunc g_drillBonBombTetherSaulKadaRuinsCStates[3];
extern SmallEntityFunc g_whiteFlashStates[3];
extern SmallEntityFunc g_mirumijeeAmbushSpawnerStates[3];
extern SmallEntityFunc g_galgalfummiArenaControllerStates[3];
extern SmallEntityFunc g_mammooSpawnerStates[2];
extern SmallEntityFunc g_saulKadaRuinsLavaSmokeStates[3];
extern SmallEntityFunc g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[3];
/* The code that reads this is linked into several files, and each of them defines its own table under this name. */
extern SmallEntityFunc g_stageSmallEntityStates[];
extern SmallEntityFunc g_kimotomaCavernsStageSmallEntityStates[];
extern SmallEntityFunc g_ninoRuinsCEnvironmentStates[2];
extern SmallEntityFunc g_ninoRuinsDEnvironmentStates[2];
extern SmallEntityFunc g_kimotomaESpawnerStates[2];

#endif
