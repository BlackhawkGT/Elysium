#include "scene_spawn_helpers.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "event_scene_views.h"
#include "scene_data.h"
#include "player_functions.h"
#include "face_animation.h"
#include "flag_names.h"
#include "map_piece.h"
#include "main_video_task.h"

/* 0x800F0328 */
void SpawnScheduledEntities(EventScene *scene)
{
    SmallEntityPlacementData *smallEntity;
    int spawnFrame;
    while (scene->cueTime >= g_eventSpawnSchedule->frame) {
        spawnFrame = g_eventSpawnSchedule->frame;
        if (spawnFrame < 0) {
            return;
        }
        if (scene->cueTime == spawnFrame) {
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->object.flags = ENTITY_ACTIVE;
                smallEntity->object.type = 0xE;
                smallEntity->object.variant = g_eventSpawnSchedule->variant;
                smallEntity->object.spawnFlags |= SPAWN_LATE_UPDATE;
                smallEntity->spawn.position = g_eventSpawnSchedule->placement.position;
                smallEntity->object.spawn.values.spawnValue = g_eventSpawnSchedule->placement.values.value;
            }
        }
        g_eventSpawnSchedule++;
    }
}

/* 0x800EFEA8 */
void Stage02Event_SetMapPiecesAndFadeOut(EventScene *scene)
{
    int i;
    switch (scene->cuePhase) {
        case 0:
            g_ticksPerFrame = 3;
            SetSpawnSchedule(g_stage02EventMapPiecesSchedule);
            scene->cuePhase++;
            scene->actorTimeData.data.stage02.rectShrink = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime > 0) {
                scene->actorTimeData.data.stage02.rectShrink = 0;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->actorTimeData.data.stage02.rectShrink < 128) {
                Stage02_ClearShrinkingScreenRect(scene);
            } else {
                for (i = 0; i < 10; i++) {
                    SetMapPieceState(
                        g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (i * 2 + 54 - g_mapCellMinX)].attribute, 1);
                }
                SpawnOpeningCrowdFromList(scene, g_stage02EventOpeningCrowdPlacements);
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 300) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    Stage02_UpdateProjectedDepth(scene);
    SpawnScheduledEntities(scene);
}
