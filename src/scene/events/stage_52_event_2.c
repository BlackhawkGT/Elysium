#include "stage52_event_spawns.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_listener.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "sera.h"
#include "stage_data.h"
#include "townsperson.h"
#include "world_functions.h"
#include "world_units.h"
#include "game_player_animation.h"
#include "main_video_task.h"
#include "stage52_scene_steps.h"
#include "main_disc.h"


/* 0x800F059C */
void Stage52EventCue3(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition;
    EntityBody *actor;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            player->flags &= ~ENTITY_VISIBLE;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            SpawnEventEntity(g_stage52EventScreenWave);
            scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 7;
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 16:
                case 24:
                case 32:
                case 40:
                case 48:
                case 56:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4--;
                    return;
                case 64:
                    RemoveEventEntity(g_stage52EventScreenWave);
                    return;
                case 620:
                    actor = scene->entitiesData.bodies[4];
                    FIObjectPlaced(actor); /* frame interpolation */
                    actor->position.components.x.parts.units = 1280;
                    actor->position.components.y.parts.units = -183;
                    actor->position.components.z.parts.units = 1280;
                    actor->rotation.heading = ANGLE_180;
                    return;
                case 2280:
                    SpawnEventEntity(g_stage52EventScreenWave);
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 1;
                    return;
                case 2296:
                case 2312:
                case 2328:
                case 2344:
                case 2360:
                case 2376:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4++;
                    return;
                case 2400:
                    StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    return;
            }
            return;
        case 2:
            if (g_screenFadeDirection == 0) {
                RemoveEventEntity(g_stage52EventScreenWave);
                g_areaTransition.state = -1;
                transition = &g_areaTransition;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x52;
                transition->area = 2;
                transition->posX = 128;
                transition->posY = -120;
                transition->posZ = 220;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            return;
    }
}

/* 0x800F0894 */
void Stage52EventCue4(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            SpawnEventEntity(&g_stage52EventPlayerGlows[0]);
            SpawnEventEntity(&g_stage52EventPlayerGlows[1]);
            player->flags |= ENTITY_VISIBLE;
            player->airborne = 2;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(128);
            player->position.components.y.value = WORLD_UNITS(-120);
            player->position.components.z.value = WORLD_UNITS(220);
            player->rotation.heading = 0;
            scene->actorTimeData.data.stage52.playerSpeed = 0;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 120:
                    SetEyeAnimation(&scene->playerFace, 0, 0);
                    SetMouthAnimation(&scene->playerFace, 0, 0);
                    break;
                case 390:
                    SpawnEventEntity(g_stage52EventPulsingGlowDisk);
                    break;
                case 1120:
                    RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
                    HoldPlayerEyes(&scene->playerFace, 27);
                    HoldPlayerMouth(&scene->playerFace, 20);
                    player->airborne = 0;
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.value = WORLD_UNITS(128);
                    player->position.components.y.value = 0;
                    player->position.components.z.value = WORLD_UNITS(220);
                    player->rotation.heading = 0;
                    scene->entitiesData.headers[14]->subPhase = 1;
                    scene->entitiesData.headers[15]->subPhase = 1;
                    SpawnEventEntity(g_stage52EventGlowOnEntity);
                    scene->entitiesData.headers[7]->subPhase = 1;
                    break;
                case 1220:
                    RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
                    scene->actorTimeData.data.stage52.playerSpeed = -24;
                    break;
                case 1227:
                    scene->actorTimeData.data.stage52.playerSpeed = -32;
                    break;
                case 1260:
                    SpawnEventEntity(g_stage52EventTrailingRibbon);
                    break;
                case 1266:
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.z.value = WORLD_UNITS(128);
                    scene->actorTimeData.data.stage52.playerSpeed = 0;
                    break;
                case 1224:
                    scene->entitiesData.headers[7]->subPhase = 1;
                    break;
                case 1275:
                    RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1420:
                    RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1460:
                    SetMouthAnimation(&scene->playerFace, 1, 0);
                    break;
                case 1500:
                    SetEyeAnimation(&scene->playerFace, 1, 0);
                    break;
                case 1520:
                    scene->entitiesData.headers[8]->subPhase = 1;
                    break;
                case 1600:
                    RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1860:
                    RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 2100:
                case 2380:
                    break;
                case 3820:
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 2:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->cuePhase++;
            break;
        case 3:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x134);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (!(g_discRequestFlags & DISC_REQUESTS_QUEUED)) {
                QueueVoiceClipSeek(0x1a);
                scene->cuePhase++;
            }
            break;
        case 5:
            if (!(g_discRequestFlags & DISC_SEEKING) && g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0x1a);
                scene->cuePhase++;
            }
            break;
        case 6:
            if (IsCurrentStreamPlaying() != 0) {
                transition = &g_areaTransition;
                g_areaTransition.state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x52;
                transition->area = 4;
                transition->posX = 128;
                transition->posY = 0;
                transition->posZ = 128;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    if (scene->actorTimeData.data.stage52.playerSpeed != 0) {
        MoveEntityLocal((EntityBody *)player, 0, 0, scene->actorTimeData.data.stage52.playerSpeed);
    }
}
