#include "frame_counter.h"
#include "boss_scene_variants.h"
#include "hover_gustaff_calls.h"
#include "boss_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "hover_gustaff.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"
#include "event_scene.h"
#include "scene_entity_functions.h"

/* 0x800F1B3C */
void HoverGustaff_SprayFlames(Actor *self)
{
    uint32_t shotSetting;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    uint32_t random;
    uint32_t nextRandom;
    int firstSpread;
    int secondSpread;
    signed char *spreads;
    short aimPoint[4];
    aimPoint[0] = 0;
    aimPoint[1] = 240;
    aimPoint[2] = 0;
    AimHoverGustaffPartAtPlayer(self, aimPoint, 4, 0);
    switch (self->phase) {
        case 0:
            self->animation = 12;
            data->timer = 60;
            self->phase = 1;
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 13;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            spreads = g_hoverGustaffShotSpreads;
            random = NEXT_RANDOM2();
            firstSpread = spreads[random & 3];
            nextRandom = NEXT_RANDOM_SEED2(random);
            g_randomSeed = nextRandom;
            secondSpread = spreads[nextRandom & 3];
            if ((g_frameCounter & 1) != 0) {
                shotSetting = g_frameCounter & 2;
                HoverGustaff_FireFlameSpray(self, firstSpread, secondSpread, shotSetting != 0);
            }
            data->timer--;
            if (*(signed char *)&data->timer == 0) {
                self->animation = 14;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->animation = 0;
            }
    }
}

signed char g_hoverGustaffShotSpreads[4] = {
    0,
    -32,
    0,
    32,
};

extern ActorSceneFunc g_hoverGustaffVariant1SceneVariants[];

/* 0x800F2FF0 */
void HoverGustaff_Variant1_RunVariant(Actor *self, EventScene *scene)
{
    g_hoverGustaffVariant1SceneVariants[self->variant](self, &g_eventScene);
}
