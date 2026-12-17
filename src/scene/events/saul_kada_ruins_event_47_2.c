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
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_video_task.h"

/* 0x8010408C */
void SaulKadaRuinsEvent47_AllowSkipAfterFadeIn(EventScene *scene)
{
    if (scene->phase == 0 && g_screenFadeDirection == 0) {
        scene->flags &= ~EVENT_SKIP_LOCKED;
        scene->phase++;
    }
    if (scene->cueTime == 85) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}
