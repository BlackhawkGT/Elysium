#ifndef MML2_COLLISION_RESOLUTION_H
#define MML2_COLLISION_RESOLUTION_H

#include "collision_probe.h"
#include "entity_pair_collision.h"
#include "game_globals.h"
#include "math_macros.h"
#include "world_functions.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern CollisionProbe g_collisionProbeQueue[64];
extern CollisionProbe *g_collisionProbeWrite;
extern EntityBody *g_collisionBodyQueue[64];
extern EntityBody **g_collisionBodyWrite;

int ResolveEntityPlatformCollision(EntityBody *obstacle, EntityBody *entity, struct EntityBody *platform, int partIndex,
                                   uint32_t contactDamage, int mode);

#endif
