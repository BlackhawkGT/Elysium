#ifndef MML2_OBJECT_STATE_DISPATCH_H
#define MML2_OBJECT_STATE_DISPATCH_H

#include "entity.h"
#include "state_tables.h"

extern SceneObjectFunc g_seraSweepingBeamCalincaTundraStates[3];
extern SceneObjectFunc g_hoverGustaffMissileSaulKadaRuinsStates[3];
extern SceneObjectFunc g_janfodenBombStates[4];
extern SceneObjectFunc g_drillBonBombStates[3];
extern SceneObjectFunc g_homingTorpedoStates[5];
extern SceneObjectFunc g_rimblemenjiGelGlobStates[3];
extern SceneObjectFunc g_rollingBombGlydesBaseStates[6];
/* The last two functions are State1's steps. */
#define g_rollingBombGlydesBaseRollSteps (&g_rollingBombGlydesBaseStates[4])
extern SceneObjectFunc g_geetzWingShotStates[3];
extern SceneObjectFunc g_seraMissileBlastStates[2];

#endif
