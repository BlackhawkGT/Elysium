#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_46_event_data.h"
#include "stage_46_explosion_data.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "main_video_task.h"

/* 0x800E8064 */
void Stage46Event3C_ExplodeAndFadeToWhite(EventScene *scene)
{
    uint8_t *fillScreen = &scene->actorTimeData.data.stage46Event3C.fillScreen;
    Model *model;
    unsigned int i;
    Stage46ExplosionSpot *spot;
    switch (scene->cueTime) {
        case 27:
            StartScreenFade(FADE_OUT_TO_WHITE, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            *fillScreen = 1;
        case 21:
        case 33:
            spot = g_stage46Event3CExplosionSpots;
            /* Counts down through zero, for 4 spawns. */
            i = 3;
            do {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->subtype = 0;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = spot->x;
                    model->position.components.y.parts.units = spot->y;
                    model->position.components.z.parts.units = spot->z;
                    model->spawn.values.spawnValue = spot->spawnValue;
                    model->spawn.values.spawnValue2 = 0;
                }
                spot++;
            } while (i-- > 0);
            break;
        case 22:
        case 28:
        case 34:
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 32);
            break;
    }
    if (g_screenFadeDirection == 0 && *fillScreen != 0) {
        EmitSolidColorPrimitive();
    }
}
