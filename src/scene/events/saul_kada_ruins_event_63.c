#include "saul_kada_ruins_endings.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_ids.h"
#include "flag_names.h"
#include "player_struct.h"
#include "player_views.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "player_functions.h"
#include "main_disc.h"
#include "screen_fade_state.h"
#include "scene_script.h"
#include "player.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "message_functions.h"


/* 0x800F8040 */
void SaulKadaRuinsEvent63_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ResetAllMessageBoxes(1);
            scene->phase = 1;
            break;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0) {
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0xf9000000;
                player->rotation.heading = 2048;
                SpawnStageEntities(g_saulKadaRuinsEvent63Entities, 5);
                BeginEventSceneTimeline(g_saulKadaRuinsEvent63CameraScript, g_saulKadaRuinsEvent63Timeline);
                AdvanceEventSceneTimeline();
                scene->step = 1;
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F81DC */
void SaulKadaRuinsEvent63_SpawnMessageTriggerAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            scene->phase++;
            break;
        case 1:
            if (g_screenFadeState.direction != 0) {
                return;
            }
            scene->phase++;
            break;
        case 2:
            if (scene->flags & EVENT_SKIPPED) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                               POOLS_REMOVE);
            SpawnStageEntities(g_saulKadaRuinsEvent63MessageTrigger, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xf9000000;
            player->rotation.heading = 2048;
            FICameraCut(); /* frame interpolation */
            g_playerLookPitch = 0;
            FinishEventScene();
            break;
    }
}

/* 0x800FB80C */
SceneWord g_saulKadaRuinsEvent63CameraScript[18] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-64, -160, -371),
    SCENE_CAMERA_ANGLE(96, 4048, 704),
    SCENE_END,
};

/* JP 0x800FB854; US 0x800FB878 */
EventStep g_saulKadaRuinsEvent63Timeline[2] = {
    EVENT_STEP(0, 0, 120, DoNothing),
    EVENT_END,
};

/* clang-format off */
/* 0x800FB794 */
EntitySpawn g_saulKadaRuinsEvent63Entities[5] = {
    { ENTITY_ACTIVE                 , 0, SPAWN_COMMON_UNIT, 0x00            , 0x02, 0, 0, 0, { 7, 0, 0, 0 }    ,    0, 0,     0,    0 },
    { ENTITY_ACTIVE                 , 1, SPAWN_SMALL   , 0x00            , 0x15, 0, 0, 0, { 0, 0, 0, 0 }    ,    0, 0,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL   , SPAWN_STAGE_TYPE, 0x19, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_A_RETURN_TO_SURFACE_ASK, 0, 0, MESSAGE_DOOR_LOCKED }    ,    0, 0, -4096, 2048 },
    { ENTITY_ACTIVE                 , 3, SPAWN_ACTOR   , 0x02            , 0x64, 0, 1, 0, { 0, 128, 160, 0 },  128, 0,  -512,    0 },
    { ENTITY_ACTIVE                 , 4, SPAWN_ACTOR   , 0x02            , 0x64, 0, 1, 0, { 0, 128, 160, 0 }, -128, 0,     0,    0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FB7F8 */
EntitySpawn g_saulKadaRuinsEvent63MessageTrigger[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_A_REAVERBOT_RAN_OFF, 0, 13, 0 }, 0, 0, 0, 0x581 },
};
/* clang-format on */
