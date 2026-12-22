#include "area_transition.h"
#include "camera.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "nino_zimmerman_scene.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_event_control.h"
#include "zimmerman_glyde_gun.h"

/* 0x800FB874 */
void NinoEvent33_HurtPlayerAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    Nino33SceneData *data = NINO33_SCENE_DATA(scene);
    ReleasePlayerFromEvent();
    RestoreSceneControlLock();
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.components.x.parts.units = data->returnX;
    player->position.components.z.parts.units = data->returnZ;
    player->action = 0xf;
    *(uint16_t *)&player->actionStep = 2;
    LaunchPlayerUpward(player, 1);
    AdjustEntityLife(player, -(uint32_t)g_entityStats[0x49]->attackDamage);
    FinishEventScene();
    ClearGameFlag(FLAG_ZIMMERMAN_SCENE_REQUESTED);
}

/* 0x800FB5DC */
void NinoEvent33_FindZimmermanAndStart(EventScene *scene)
{
    Player *player = &g_player;
    SceneCamera *camera = &g_sceneCamera;
    Nino33SceneData *data = NINO33_SCENE_DATA(scene);
    Actor *zimmerman;
    int aliveActors;
    int heading;
    EntityPosition cameraTarget;
    switch (scene->phase) {
        case 0:
            zimmerman = g_actors;
            for (aliveActors = g_actorLiveMask; aliveActors != 0; aliveActors <<= 1) {
                if (aliveActors < 0 && zimmerman->type == 0x49 &&
                    (signed char)zimmerman->spawn.settings.spawnSetting3 != 0) {
                    data->actor = zimmerman;
                    break;
                }
                zimmerman++;
            }
            BeginEventSceneTimeline(g_ninoEvent33CameraScript, g_ninoEvent33Timeline);
            camera->glides &= 0xf0;
            FICameraCut(); /* frame interpolation */
            camera->usesPosition = 1;
            camera->focusSpeed[0] = 0;
            camera->glides &= 0xf;
            camera->focusSpeed[1] = 0;
            camera->focusSpeed[2] = 0;
            camera->headingSpeed = 0;
            camera->pitchSpeed = 0;
            camera->distanceSpeed = 0;
            camera->positionSpeed[0] = 0;
            camera->positionSpeed[1] = 0;
            camera->positionSpeed[2] = 0;
            cameraTarget.z.value = 0;
            cameraTarget.x.value = 0;
            cameraTarget.y.value = -0x8400000;
            /* The game does the same work on both branches. */
            if (GetDistanceXZ(&player->position.coordinates, &cameraTarget) > 1408) {
                heading = GetHeadingTo(&cameraTarget, &player->position.coordinates);
                MovePositionAtHeading(&cameraTarget, heading, 0, 0, -22528);
                cameraTarget.x.value += player->position.components.x.value;
                cameraTarget.z.value += player->position.components.z.value;
            } else {
                heading = GetHeadingTo(&cameraTarget, &player->position.coordinates);
                MovePositionAtHeading(&cameraTarget, heading, 0, 0, -22528);
                cameraTarget.x.value += player->position.components.x.value;
                cameraTarget.z.value += player->position.components.z.value;
            }
            camera->follow = 2;
            camera->focusShift[0] = 0;
            camera->focusShift[1] = -0x800000;
            camera->focusShift[2] = 0;
            camera->position[0] = cameraTarget.x.value;
            camera->position[1] = cameraTarget.y.value;
            camera->position[2] = cameraTarget.z.value;
            data->returnX = player->position.components.x.parts.units;
            data->returnZ = player->position.components.z.parts.units;
            ResetSceneViewState();
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            }
            break;
    }
}

/* 0x800FB910 */
void NinoEvent33_BouncePlayerUp(EventScene *scene)
{
    Player *player = &g_player;
    Actor *actor;
    actor = scene->actorTimeData.data.nino33.actor;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation((signed char)actor->spawn.settings.spawnSetting3 + 0x80, 0,
                                   PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if ((ZIMMERMAN_DATA(actor)->status & 8) == 0) {
                player->velocity.y = -512;
                RequestPlayerAnimation(0x22, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, (int)player->rotation.heading, 0,
                                  (int)player->velocity.y, 0);
            player->velocity.y += 64;
            if (player->velocity.y <= 0) {
                return;
            }
            AdvanceEventSceneCue(1);
            break;
    }
}
