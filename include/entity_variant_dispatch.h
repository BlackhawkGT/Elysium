#ifndef MML2_ENTITY_VARIANT_DISPATCH_H
#define MML2_ENTITY_VARIANT_DISPATCH_H

#include "entity_dispatch.h"
#include "entity_pool_updates.h"
#include "fingerii.h"
#include "handler_tables.h"
#include "state_tables.h"

typedef void (*FingeriiVariantFunc)(Actor *, FingeriiRisingData *);

extern ActorFunc g_bolaDefeatUpdates[];
extern UnitFunc g_candleFlameYosyonkeVariants[];
extern ModelFunc g_blitzkriegShockwaveVariants[];
extern SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsVariants[];
extern FingeriiVariantFunc g_fingeriiVariants[4];

#endif
