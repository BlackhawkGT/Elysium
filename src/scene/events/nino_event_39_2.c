#include "area_transition.h"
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
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "game_player_animation.h"
#include "main_resource_updates.h"
#include "scene_functions.h"

/* 0x800FC540 */
void NinoEvent39_TurnPlayerAndUnlockSkip(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->flags &= ~EVENT_SKIP_LOCKED;
        g_playerRotY = 1024;
    }
    RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
}

/* 0x800FC090 */
void NinoEvent39_RunSkippableTimeline(EventScene *scene)
{
    void (*playCue)(void *scene);
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800FC340 */
void NinoEvent39_ChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 119) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x17;
        transition->area = 1;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}
