#include "sulphur_bottom_deck_event_59_spawns.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "sulphur_bottom_deck_event_59_steps.h"

/* 0x800F5ADC */
void SulphurBottomDeckEvent59_Part5_BlastDeckAndChangeStage(EventScene *scene)
{
    Model *model;
    int count;
    switch (scene->phase) {
        case 0:
            for (count = 0; count < 4; ++count) {
                SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(
                    &g_sulphurBottomDeckEvent59SpriteRowsFacingBackSpots[count]);
            }
            for (count = 0; count < 11; ++count) {
                SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(&g_sulphurBottomDeckEvent59EffectSpots[count]);
            }
            for (count = 0; count < 6; ++count) {
                SulphurBottomDeckEvent59_SpawnSmoke(&g_sulphurBottomDeckEvent59EffectSpots[count]);
            }
            scene->phase++;
            return;
        case 1:
            switch (scene->cueTime) {
                case 60:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 0);
                    model = CreateCommonModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 7;
                        model->variant = 0x10;
                        model->position.components.x.parts.units = 1088;
                        model->position.components.y.parts.units = 3808;
                        model->position.components.z.parts.units = -3136;
                        model->spawn.values.spawnValue = 0x200;
                        model->spawn.values.spawnValue2 = 0;
                    }
                    model = CreateCommonModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 8;
                        model->variant = 0;
                        model->position.components.x.parts.units = 1536;
                        model->position.components.y.parts.units = 3808;
                        model->position.components.z.parts.units = -3648;
                        model->spawn.values.spawnValue = 0x100;
                        model->spawn.values.spawnValue2 = 0x3c;
                    }
                    SulphurBottomDeckEvent59_SpawnSmoke(&g_sulphurBottomDeckEvent59BlastSpots.blastSpot1);
                    SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(
                        &g_sulphurBottomDeckEvent59BlastSpots.blastSpot1);
                    SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(
                        &g_sulphurBottomDeckEvent59BlastSpots.blastSpot2);
                    return;
                case 90:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                    SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(&g_sulphurBottomDeckEvent59LateEffectSpot1);
                    return;
                case 100:
                    SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(&g_sulphurBottomDeckEvent59LateEffectSpot2);
                    return;
                case 120:
                    SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(&g_sulphurBottomDeckEvent59LateEffectSpot3);
                    return;
                case 150:
                    SpawnEventEntity(g_sulphurBottomDeckEvent59BonneDrache);
                    scene->phase++;
                    return;
            }
            break;
        case 2:
            if (scene->cueTime == 240) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                BeginCurrentStreamFade(8);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                QueueDiscFile(0x124);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(2);
                scene->phase++;
                return;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                GoToSulphurBottomDeckArea(4);
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x800FAAB4 */
/* The low byte of each extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59SpriteRowsFacingBackSpots[4] = {
    { -768, 2816, -4096, 2 },
    { 4352, 2560, -8960, 0 },
    { 4352, 2016, -12288, 0 },
    { 3840, 3232, -5120, 1 },
};

/* 0x800FAAD4 */
/* The low byte of the extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot1 = { 3904, 1664, -9216, 2 };

/* 0x800FAADC */
/* The low byte of the extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot2 = { 256, 2224, -7168, 0 };

/* 0x800FAAE4 */
/* The low byte of the extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot3 = { 976, 5248, -6912, 1 };
