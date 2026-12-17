#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "models_props.h"
#include "player.h"
#include "player_views.h"
#include "position_spot.h"
#include "save_data.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "flying_ship_dock_lowered.h"
void PlacePlayerRelativeToModel();


/* 0x800F3B80 */
void FlyingShipDockProps_LiftWaitAtTop(Model *self)
{
    int interacted;
    SmallEntity *spawned;
    if (self->phase == 0) {
        self->phase = 1;
        self->spawn.settings.spawnSetting2 = 0;
        PlaceAttachedGlow(PROP_DATA(self)->unitData.unit.unit, &g_flyingShipDockHighSpot);
    }
    interacted = FlyingShipDockProps_WaitForInteraction(self);
    if (interacted != 0) {
        if (PROP_DATA(self)->unitData.unit.activated == 0) {
            spawned = CreateSmallEntity();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 0x1b;
                spawned->variant = 0;
                spawned->spawn.values.spawnValue = 0x21;
                spawned->spawn.settings.spawnSetting3 = 6;
                spawned->extra.gameFlag = -1;
                PROP_DATA(self)->unitData.unit.activated = 1;
            }
        }
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F5BA0 */
uint32_t StageProps_CarryPlayerOrJohnny(Model *self, PropData *data)
{
    Actor *actor;
    short y;
    ResidualVector ahead;
    switch ((signed char)self->spawn.settings.spawnSetting2) {
        case 1:
            if (TryPlayerInteractWithModel(self) == 2) {
                PlacePlayerRelativeToModel(self, 0, 0, 0, 88);
                data->riderHeightData.timer = g_playerPosY.parts.units;
                return 1;
            }
            self->spawn.settings.spawnSetting2 = 0;
            break;
        case 2:
            actor = &g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX];
            if ((actor->flags & ENTITY_ACTIVE) != 0 && actor->type == 0x3d) {
                ahead = MakeHeadingVectorXZ(self->rotation.heading, 44);
                actor->position.components.x.parts.units = self->position.components.x.parts.units + ahead.x;
                actor->position.components.y.parts.units = self->position.components.y.parts.units + 220;
                actor->position.components.z.parts.units = self->position.components.z.parts.units + ahead.z;
                actor->rotation.heading = self->rotation.heading + ANGLE_180;
                data->riderHeightData.timer = actor->position.components.y.parts.units;
                return 1;
            }
            break;
    }
    return 0;
}

/* 0x800F3D8C */
void FlyingShipDockProps_LiftRaiseWhenCalled(Model *self)
{
    int raised;
    uint32_t carrying;
    Model *linkedModel;
    PropData *dockData = PROP_DATA(self);
    linkedModel = &g_models[self->spawn.settings.spawnSetting - MODEL_FIRST_INDEX];
    switch (self->phase) {
        case 0:
            if ((signed char)linkedModel->spawn.settings.spawnSetting == 0) {
                PlaceAttachedGlow(dockData->unitData.unit.unit, &g_flyingShipDockHighSpot);
                self->velocity.y = 0;
                ENTITY_START_PHASE(self, 1);
            }
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                FlyingShipDockProps_WaitForInteraction(self);
                return;
            }
            StageProps_CarryPlayerOrJohnny(self, dockData);
            break;
        case 1:
            raised = RaiseStageProp(self);
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                carrying = FlyingShipDockProps_WaitForInteraction(self);
            } else {
                carrying = StageProps_CarryPlayerOrJohnny(self, dockData);
            }
            if (raised != 0) {
                if (carrying != 0) {
                    self->step = 1;
                } else {
                    self->step = 0;
                }
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}
