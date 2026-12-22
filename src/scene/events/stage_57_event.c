#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_resource_updates.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E73F0 */
void Stage57Event_RunStaffRoll(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            cueFunction(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            g_staffRollSkipped = 1;
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            if (FixingOriginalBugs()) SetSongLevelToFull(); /* bug fix */
            FadeOutAudioChannels(0x30, 273, 0);
            EVENT_START_STEP(scene, 2);
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        EVENT_START_STEP(scene, 2);
        Stage57Event_FinishStaffRoll(scene);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E72D4 */
void Stage57Event_StartStaffRoll(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_staffRollCameraScript, g_staffRollTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            SetGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(256);
            player->position.components.y.value = 0;
            player->position.components.z.value = WORLD_UNITS(-176);
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            ZeroWordRange(STAFF_ROLL_DATA(scene), LAST_WORD(*STAFF_ROLL_DATA(scene)));
            STAFF_ROLL_DATA(scene)->roll.tint = 2048;
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
            }
            break;
    }
}

/* 0x800E75F8 */
void Stage57Event_RunStaffRollPictures(EventScene *scene)
{
    g_staffRollPictureSteps[scene->cuePhase](scene, &g_audioStreamState);
    Stage57Event_DimOrBrightenTint(scene);
    Stage57_DrawScreenTint(scene);
}

/* Timing follows the stream's beat counter. */
/* 0x800E769C */
void Stage57Event_WaitForPictureBeat(EventScene *scene, AudioStreamState *stream)
{
    StaffRollData *data = STAFF_ROLL_DATA(scene);
    scene->flags &= ~EVENT_SKIP_LOCKED;
    if (STAFF_ROLL_BEATS(&g_audioStreamState) == 10) {
        data->nextBeat = 22;
        data->roll.tintChange = 1;
        EVENT_START_CUE_PHASE(scene, 2);
    }
}

/* 0x800E78C4 */
void Stage57Event_FadeOutAfterPictures(EventScene *scene, AudioStreamState *stream)
{
    if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E7D9C */
void Stage57Event_DimOrBrightenTint(EventScene *scene)
{
    StaffRollData *data = STAFF_ROLL_DATA(scene);
    switch (data->roll.tintChange) {
        case 0:
            return;
        case 1:
            data->roll.tint -= 32;
            if (data->roll.tint < 1280) {
                data->roll.tint = 1280;
                data->roll.tintChange = 0;
            }
            break;
        case 2:
            data->roll.tint += 32;
            if (data->roll.tint > 2048) {
                data->roll.tint = 2048;
                data->roll.tintChange = 0;
                return;
            }
            break;
    }
}

/* 0x800E7298 */
void PlayStage57Event(EventScene *scene)
{
    g_staffRollSteps[scene->step](scene);
}

/* 0x800E83F8 */
SceneWord g_staffRollCameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* JP 0x800E8400; US 0x800E83F0 */
EventStep g_staffRollTimeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage57Event_RunStaffRollPictures),
    EVENT_END,
};
