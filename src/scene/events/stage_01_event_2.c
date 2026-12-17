#include "area_transition.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_disc.h"
#include "scene_functions.h"
#include "world_map_departure.h"
#include "player.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "world_map_views.h"
#include "world_map_events.h"
#include "message_functions.h"


/* 0x800E7F80 */
void Stage01Event_ChangeAreaAndFinish(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            scene->phase++;
        case 1:
            scene->phase = 2;
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = data->stage;
            transition->area = data->area;
            transition->posX = data->posX;
            transition->posY = data->posY;
            transition->posZ = data->posZ;
            transition->angle = data->angle;
            transition->fadeIn = 0xff;
            transition->fadeOut = data->map.leaveFade;
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            g_player.flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            /* -1 clears the pending voice clip seek. */
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800E7E28 */
void Stage01Event_PickDestination(EventScene *scene)
{
    EntityBody *cursor;
    uint8_t *mapFlags = scene->actorTimeData.data.bytes;
    WorldMapDeparture *data = (WorldMapDeparture *)mapFlags;
    *mapFlags &= 0xfc;
    switch (scene->phase) {
        case 0:
            MoveCursorWithAnalogStick(scene);
            if (*mapFlags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
                Stage01_SyncLinkedEntityXZ(scene);
            }
            Stage01_KeepTargetInView(scene);
            if (*mapFlags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
                Stage01_PushCursorOffLinkedIcon(scene);
            }
            Stage01_KeepTargetInView(scene);
            if (Stage01_FindCursorTarget(scene) != 0) {
                cursor = WORLD_MAP(scene)->cursor;
                cursor->subPhase = (*mapFlags & 2) != 0 ? 3 : 2;
                data->map.hintHidden = 1;
                scene->phase++;
            }
            break;
        case 1:
            cursor = WORLD_MAP(scene)->cursor;
            if (cursor->subPhase == 3) {
                if (GetMessageBoxStatus(1) == 0 && g_drawBufferIndex != 0) {
                    StartScreenFade(FADE_DIM_TO_BLACK, 0);
                    EVENT_START_STEP(scene, 2);
                }
            }
            break;
    }
    Stage01_UpdateMessageBox(scene);
    Stage01_DrawMarkers(scene);
    Stage01_DrawBackgroundTiles(scene);
    AdvanceEventSceneTimeline();
}
