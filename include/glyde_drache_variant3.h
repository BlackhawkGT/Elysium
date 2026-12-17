#ifndef MML2_GLYDE_DRACHE_VARIANT3_H
#define MML2_GLYDE_DRACHE_VARIANT3_H
#include "glyde_drache_ace_states.h"
#include "entity_stats.h"
#include "struct_copies.h"
#include "flag_names.h"
#include "player.h"
extern ModelFunc g_glydeDracheAceVariant3States[4];
extern CollisionShape g_glydeDracheAceVariant3CollisionShape;
void UpdateGlydeDracheAce_Variant3(struct Model *self);
void GlydeDracheAce_Variant3_Init(struct Model *self);
uint8_t *GlydeDrache_FireShotAtPlayer(struct Model *self, int side, int maxAim);
#endif
