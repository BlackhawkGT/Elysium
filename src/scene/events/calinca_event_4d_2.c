#include "angles.h"
#include "dialogue_event.h"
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
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_scene_state.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E8580 */
void CalincaEvent4D_LearnJoeKnowsRollsFather(EventScene *scene)
{
    int result;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_FRIENDS_OF_JOE);
            scene->phase = 1;
        case 1:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                scene->phase = 2;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_DONT_THINK_SO);
                return;
            }
            break;
        case 2:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                scene->phase = 3;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_SEEN_IN_JOES_LAB);
                return;
            }
            break;
        case 3:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                scene->phase = 4;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_JOE_KNOWS_FATHER);
                return;
            }
            break;
        case 4:
            switch (scene->cuePhase) {
                case 0:
                    scene->actorTimeData.data.look.heading = 3840;
                    scene->actorTimeData.data.look.turnSpeed = 128;
                    scene->actorTimeData.data.look.body.delay = 4;
                    scene->cuePhase = 1;
                case 1:
                    scene->actorTimeData.data.look.body.delay--;
                    if (scene->actorTimeData.data.look.body.delay != 0) {
                        break;
                    }
                    scene->actorTimeData.data.look.body.heading = 256;
                    scene->cuePhase = 2;
                case 2:
                    result = TurnEntityToward((struct EntityBody *)&g_player,
                                              scene->actorTimeData.data.look.body.heading, 128);
                    if (result == 0) {
                        scene->cuePhase = 3;
                        return;
                    }
                    break;
                case 3:
                    result = GetMessageBoxStatus(0);
                    if (result == 0) {
                        scene->phase = 0;
                        EVENT_RESET_CUE_PHASES(scene);
                        AdvanceEventSceneCue(1);
                    }
            }
    }
}
