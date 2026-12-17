#include "angles.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "message_window_views.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "puurian_harin_miroc.h"
#include "reaverbot_functions.h"
#include "roll.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F4F88 */
void Miroc_FollowRoute(Actor *self)
{
    short *route;
    MirocData *data;
    short routeHeading;
    int previousSway;
    data = MIROC_DATA(self);
    switch (self->phase) {
        case 0:
            if (g_eventSceneFlags != 0) {
                return;
            }
            data->status = 0x4a;
            ENTITY_START_PHASE(self, 1);
            self->animation = 2;
            self->headTurnData.wavePhase = 0;
            route = data->route;
            routeHeading = *route++;
            data->targetHeading = routeHeading;
            switch (routeHeading) {
                case 1:
                    self->step = 0;
                    data->wanderTimer = 90;
                    ENTITY_RESET_PHASE(self);
                    self->spawn.settings.spawnSetting = 0;
                    return;
                case -1:
                    ENTITY_START_STATE(self, 5);
                    return;
            }
            self->headPitchData.routeCoordinate = *route++;
            data->route = route;
            break;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->targetHeading, 256) == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            switch (data->targetHeading) {
                case 0:
                    if (self->position.components.z.parts.units <= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
                case ANGLE_90:
                    if (self->position.components.x.parts.units <= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
                case ANGLE_180:
                    if (self->position.components.z.parts.units >= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
                case ANGLE_270:
                    if (self->position.components.x.parts.units >= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
            }
            break;
    }
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    previousSway = self->headTurnData.wavePhase;
    self->headTurnData.wavePhase += 128;
    previousSway = *(rcossin_tbl + (previousSway & ANGLE_MASK) * 2 + 1) * 3 >> 9;
    MoveEntityLocal(
        (struct EntityBody *)self,
        ((*(rcossin_tbl + (self->headTurnData.wavePhase & ANGLE_MASK) * 2 + 1) * 3 >> 9) - previousSway) * 16, 0, -640);
}

/* JP 0x800F1538; US 0x800F1560 */
void Roll_AbandonedMine_TurnAlongPath(Actor *self, RollTalkerData *data)
{
    RollPathPoint *path;
    int turnLeft;
    switch (self->phase) {
        case 0:
            self->spawn.settings.spawnSetting2 = 0;
            self->velocity.z = 0;
            self->phase++;
        case 1:
            if (self->spawn.settings.spawnSetting == 1) {
                path = g_rollAbandonedMineArea0Path;
            } else {
                path = g_rollAbandonedMineArea1Path;
            }
            if (path[data->pathPoint].command >= 0) {
                self->step = 2;
                self->phase = 0;
                break;
            }
            turnLeft = TurnEntityToward((struct EntityBody *)self, path[data->pathPoint].heading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 56) {
                self->phase++;
            }
            break;
        case 2:
            break;
    }
    if ((data->behavior & ROLL_IGNORES_EXAMINE) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            BeginDialogueWithEntity((EntityBody *)self, self->spawn.settings.spawnSetting3 & 0x80 ? 0x12 : 2, 0,
                                    self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}
