#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "manda_ruins_event_0f.h"
#include "manda_ruins_later_scenes.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x80104374 */
void MandaRuinsEvent0F_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PlayVoiceClip(0x13);
            scene->phase++;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                if (TryEnterPlayerEventState() == 0) {
                    EVENT_START_STEP(scene, 1);
                    PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                    PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                    PLAYER_DATA(player)->scene.eyesHeld = 0;
                    PLAYER_DATA(player)->scene.mouthHeld = 0;
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.value = 0;
                    player->position.components.y.value = 0xfef00000;
                    player->position.components.z.value = 0xf8600000;
                    player->rotation.heading = 2048;
                    RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                    BeginEventSceneTimeline(g_mandaRuinsEvent0FCameraScript, g_mandaRuinsEvent0FTimeline);
                }
            }
    }
}

/* 0x80104904 */
void MandaRuinsEvent0F_SpawnRings(EventScene *scene)
{
    if (scene->cueTime >= 0 && (scene->cueTime & 1) == 0) {
        SpawnEffectRing(scene);
    }
}

/* 0x80104890 */
void MandaRuinsEvent0F_HidePlayerAndSpawnRings(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        scene->actorTimeData.data.mandaRuins0F.ringCount = 0;
        player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
        StartCameraShake(CAMERA_SHAKE_FORCE, 160, 0);
    }
    if (scene->cueTime > 50 && (scene->cueTime & 1) == 0) {
        SpawnEffectRing(scene);
    }
}

/* 0x80104510 */
void MandaRuinsEvent0F_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeState.direction == 0) {
                if (g_screenFadeState.overlay != 0) {
                    transition->state = 2;
                    transition->placement = 0;
                    transition->doorId = 0;
                    transition->doorParam = 0;
                    transition->stage = 0x12;
                    transition->area = 0;
                    transition->posX = 0;
                    transition->posY = -272;
                    transition->posZ = -1952;
                    transition->angle = 2048;
                    transition->fadeIn = 0xff;
                    transition->fadeOut = 2;
                    scene->phase++;
                    return;
                }
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x12;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -272;
                transition->posZ = -1952;
                transition->angle = 2048;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            {
                Player *player = &g_player;
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                player->airborne = 0;
                SetGameFlag(0x59f);
                FinishEventScene();
            }
            break;
    }
}

/* 0x801049E8 */
void MandaRuinsEvent0F_SetMapPiecesAndClearEntities(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 2);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 2);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 2);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (65 - g_mapCellMinX)].attribute, 2);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (67 - g_mapCellMinX)].attribute, 2);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            break;
    }
}

/* 0x801046E8 */
void MandaRuinsEvent0F_ShakeAndWalkPlayerForward(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    uint8_t sceneFlags;
    switch (scene->cueTime) {
        case 0:
            sceneFlags = scene->flags;
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 0;
            scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            break;
        case 60:
            StartCameraShake(CAMERA_SHAKE_FORCE, 256, 0);
            StartVibration(0, 0x1000050);
            break;
        case 100:
            RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 64;
            break;
        case 104:
        case 118:
        case 132:
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 80;
            break;
        case 110:
        case 124:
        case 140:
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 64;
            break;
        case 150:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x12;
            transition->area = 6;
            transition->posX = 256;
            transition->posY = -1;
            transition->posZ = -760;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, scene->actorTimeData.data.mandaRuins0F.playerSpeed);
}

/* 0x80108A1C */
EventStep g_mandaRuinsEvent0FTimeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MandaRuinsEvent0F_ShakeAndWalkPlayerForward),
    EVENT_STEP(0, 1, 100, MandaRuinsEvent0F_HidePlayerAndSpawnRings),
    EVENT_STEP(0, 2, 35, MandaRuinsEvent0F_SpawnRings),
    EVENT_STEP(0, 3, 65, DoNothing),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, MandaRuinsEvent0F_ShowPlayerAndChangeStage),
    EVENT_STEP(0, 5, 180, MandaRuinsEvent0F_SetMapPiecesAndClearEntities),
    EVENT_END,
};

/* 0x80104BA0 */
void SpawnEffectRing(EventScene *scene)
{
    PaddedShortVector center = g_mandaRuinsEvent0FRingCenter;
    ShortVector position;
    unsigned int k;
    int angle;
    Unit *unit;

    for (k = 4; k-- > 0;) {
        angle = (k * ANGLE_90 + scene->actorTimeData.data.mandaRuins0F.ringCount * 256) & ANGLE_MASK;
        position.x = (center.x + (((rcossin_tbl + 1)[angle * 2] * 9) >> 7)) << g_mapScaleShift;
        position.z = (center.z + ((rcossin_tbl[angle * 2] * 9) >> 7)) << g_mapScaleShift;
        position.y = center.y << g_mapScaleShift;
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 3;
            unit->spawnFlags = 5;
            unit->variant = 0x15;
            unit->position.x = position.x;
            unit->position.y = position.y;
            unit->position.z = position.z;
            unit->spawn.values.spawnValue = angle;
        }
    }
    scene->actorTimeData.data.mandaRuins0F.ringCount++;
}

/* 0x80104944 */
void MandaRuinsEvent0F_ShowPlayerAndChangeStage(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player;
    if (scene->cueTime == 80) {
        g_areaTransition.state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x12;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = -272;
        transition->posZ = -1952;
        transition->angle = 2048;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        player = &g_player;
        player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
        player->airborne = 0;
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        AdvanceEventSceneCue(1);
    }
}
