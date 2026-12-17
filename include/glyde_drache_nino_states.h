#ifndef MML2_GLYDE_DRACHE_NINO_STATES_H
#define MML2_GLYDE_DRACHE_NINO_STATES_H
#include "effect_functions.h"
#include "drache_ships.h"
#include "glyde_drache_nino_defeat.h"

typedef union GlydeDracheWork {
    GlydeDracheData fields;
    struct {
        uint32_t hit;
        uint32_t hitPosition;
        uint32_t motionFlags;
        uint32_t timers;
    } words;
} GlydeDracheWork;

extern ModelFunc g_glydeDracheNinoRoofStates[];
extern ModelFunc g_glydeDracheNinoRoofSteps[6];
int GlydeDrache_ApplyDamage(struct Model *self);
int GlydeDrache_NinoRoof_TestMapCollision(struct Model *self);
void GlydeDrache_NinoRoof_Fight(struct Model *self);
#endif
