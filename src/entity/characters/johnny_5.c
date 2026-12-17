#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_paths.h"
#include "johnny_defense_platform_functions.h"
#include "player.h"
#include "scene_entity_functions.h"
#include "scalar_types.h"

/* 0x800EF530 */
void Johnny_DefensePlatform_RunToGoal(Actor *self)
{
    EntityPosition *position;
    uint8_t nextStep;
    EntityPosition *routePoint;
    JohnnyDefensePlatformPath *path;
    Model *model;
    int angle;
    int distance;
    EntityPosition goal = {0}; /* original stack */
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);

    goal.x.parts.units = data->goalX;
    goal.z.parts.units = data->goalZ;
    ReadDefensePlatformFractions(&goal, 0x1F800370); /* original stack */
    position = &self->position.coordinates;
    angle = GetHeadingTo(&goal, position);
    if (self->phase == 0) {
        self->animation = 2;
        data->status = 0x20;
        self->velocity.z = -320;
        self->headTurnData.running = 1;
        ENTITY_START_PHASE(self, 1);
    }
    angle = TurnEntityToward((EntityBody *)self, angle, 64);
    if (angle + 512U <= 1024) {
        MoveEntityLocal((EntityBody *)self, 0, 0, -320);
    }
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    distance = GetDistanceXZ(position, &goal);
    if (distance <= 32) {
        self->step = data->nextStep;
        ENTITY_RESET_PHASE(self);
    }
    nextStep = data->nextStep;
    switch (nextStep) {
        case 4:
            path = &g_johnnyDefensePlatformPaths[self->variant];
            routePoint = &path->points[data->target];
            distance = GetDistanceXZ(position, routePoint);
            if (distance < 512) {
                self->step = data->nextStep;
                ENTITY_RESET_PHASE(self);
            }
            if (angle + 256U >= 512) {
                return;
            }
            if ((*(signed char *)&self->spawn.settings.spawnSetting & 0x11 << data->target) != 0) {
                return;
            }
            if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
                Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
        case 5:
            if (Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(self, data) != 0) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
        case 6:
            model = &g_models[data->target - MODEL_FIRST_INDEX];
            if ((model->flags & ENTITY_ACTIVE) == 0 || model->type != 0x25) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            /* Compares the addresses without their memory segment bits. */
            if (((uintptr_t)model->touchedEntity & 0x1fffff) == ((uintptr_t)self & 0x1fffff)) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            data->goalX = model->position.components.x.parts.units;
            data->goalZ = model->position.components.z.parts.units;
            return;
    }
}
