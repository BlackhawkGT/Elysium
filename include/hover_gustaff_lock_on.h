#ifndef MML2_HOVER_GUSTAFF_LOCK_ON_H
#define MML2_HOVER_GUSTAFF_LOCK_ON_H

#include "entity.h"
#include "collision_shape.h"
#include "lock_on_reticle.h"
#include "state_tables.h"

extern CollisionShape g_hoverGustaffLockOnCollisionShape;
extern ReticlePiece g_hoverGustaffLockOnFlares[8];
extern SceneObjectFunc *g_hoverGustaffLockOnSaulKadaRuinsVariantStates[2];
void HoverGustaffLockOn_DrawNearPlayer(SceneObject *self);

#endif
