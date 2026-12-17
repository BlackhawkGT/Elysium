#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "game_player_animation.h"
#include "sulphur_bottom_deck_event_59_steps.h"

/* 0x800F4D34 */
void SulphurBottomDeckEvent59_ClearFourthKeyAndStart(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    void *track;
    Model *model;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ClearGameFlag(ITEM_FLAG_BASE + ITEM_FOURTH_KEY);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = WORLD_UNITS(-480);
                player->position.components.y.value = 0;
                player->position.components.z.value = WORLD_UNITS(-1056);
                player->rotation.heading = ANGLE_180;
                InitializeDualMotionTrack(track, g_sulphurBottomDeckEvent59PlayerEyeAnimations,
                                          g_sulphurBottomDeckEvent59PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                SetMapPieceFlagBit(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                   1);
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 3;
                    model->type = 1;
                    model->variant = 2;
                    model->spawnFlags |= SPAWN_LATE_UPDATE;
                    model->position.components.x.parts.units = -592;
                    model->position.components.y.parts.units = 0;
                    model->position.components.z.parts.units = -896;
                    model->rotation.heading = ANGLE_180;
                    model->spawn.settings.spawnSetting = 1;
                    model->step = 0;
                    data->model = (EntityBody *)model;
                    data->modelPresent = 1;
                } else {
                    data->modelPresent = 0;
                }
                data->sceneResumed = 0;
                data->cameraShake = 0;
                BeginEventSceneTimeline(g_sulphurBottomDeckEvent59CameraScript, g_sulphurBottomDeckEvent59Timeline);
                AdvanceEventSceneTimeline();
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(1);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(1);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                SpawnEventEntity(g_sulphurBottomDeckEvent59Jakko);
                scene->step = 1;
                scene->phase = 0;
            }
    }
}

/* 0x800F5A68 */
void SulphurBottomDeckEvent59_Part4_HidePlayerAndChangeToArea3(EventScene *scene)
{
    if (scene->phase == 0 && scene->cueTime == 60) {
        AdvanceEventSceneCue(1);
        g_playerFlags &= ~ENTITY_VISIBLE;
        scene->flags |= EVENT_SKIP_LOCKED;
        GoToSulphurBottomDeckArea(3);
        scene->phase = 0;
    }
}

/* 0x800F6FB0 */
void SulphurBottomDeckEvent59_SpawnSpriteRowsFacingSide(PositionSpot *placement)
{
    uint8_t setting;
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x20;
        unit->variant = 1;
        unit->position.x = placement->x;
        unit->position.y = placement->y;
        unit->position.z = placement->z;
        unit->extra.heading = ANGLE_90;
        setting = placement->extraData.extraLow;
        unit->spawn.settings.spawnSetting2 = 8;
        unit->spawn.settings.spawnSetting = setting;
        unit->spawn.settings.spawnSetting3 = 1;
        unit->spawn.settings.spawnSetting4 = 0;
    }
}

/* JP 0x800FA744; US 0x800FA7B8 */
/* The last step ends the timeline. A time of -1 waits for a cue to move on. */
EventStep g_sulphurBottomDeckEvent59Timeline[29] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part0_WalkPlayerForward),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part0_WalkPlayerInAndTalk),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part1_StartDeckEffects),
    EVENT_STEP(2, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part2_PlacePlayerThenChangeToArea2),
    EVENT_STEP(3, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part3_ChangeToArea0),
    EVENT_STEP(4, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part4_PlacePlayerInFadingQuake),
    EVENT_STEP(4, 1, 130, SulphurBottomDeckEvent59_Part4_StartLightShake),
    EVENT_STEP(4, 2, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part4_ShakeUntilCueTime120),
    EVENT_STEP(4, 3, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part4_HidePlayerAndChangeToArea3),
    EVENT_STEP(5, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part5_BlastDeckAndChangeStage),
    EVENT_STEP(6, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part6_FadeInThenOutToArea2),
    EVENT_STEP(7, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlacePlayerAndFadeIn),
    EVENT_STEP(7, 1, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlayerTalks),
    EVENT_STEP(7, 2, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlayerWalksForwardAndTalks),
    EVENT_STEP(7, 3, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_WaitForCueTime280),
    EVENT_STEP(7, 4, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlayerTalksThroughQuake),
    EVENT_STEP(7, 5, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_SetPlayerFaceAtCueTime510),
    EVENT_STEP(7, 6, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_WaitForCueTime807),
    EVENT_STEP(7, 7, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlacePlayerAndStartAnimation89),
    EVENT_STEP(7, 8, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_TalkThenFadeToVoice),
    EVENT_STEP(8, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part8_FadeInThenChangeToArea5),
    EVENT_STEP(9, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part9_PlayerRunsInAndStops),
    EVENT_STEP(9, 1, 300, SulphurBottomDeckEvent59_Part9_BigHitWithFlash),
    EVENT_STEP(9, 2, 150, SulphurBottomDeckEvent59_Part9_RepeatedHits),
    EVENT_STEP(9, 3, 105, SulphurBottomDeckEvent59_Part9_MoveSlot2AndRepeatedHits),
    EVENT_STEP(9, 4, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part9_HitsThenFadeToWhite),
    EVENT_STEP(9, 5, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part9_ClearFadeAndRemoveModels),
    EVENT_STEP(9, 6, 150, SulphurBottomDeckEvent59_Part9_SpawnSideSpritesAndFadeAudio),
    EVENT_END,
};
