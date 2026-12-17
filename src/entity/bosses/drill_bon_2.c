#include "actor_animation_status.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "drill_bon_calls.h"
#include "drill_bon_steps.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hover_gustaff.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800EA958 */
void DrillBon_SaulKadaRuinsB_Variant1_Init(Actor *self)
{
    HoverGustaffData *data;
    data = (HoverGustaffData *)&self->data;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    data->statusData.bytes.animationFrame = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = g_entityStats[self->type][self->subtype].life << 2;
    self->life = self->maxLife;
    self->collisionShape = &g_drillBonSaulKadaRuinsBVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    data->secondHit.flags = 0;
    data->statusData.bytes.statusLow = 0;
    self->type = 0x64;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    self->type = 0x48;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
}

/* 0x800EEAA4 */
void DrillBon_CarryUntilThrown(Actor *self)
{
    int liftedEntityRelease;
    LongVector throwVector;
    DrillBonData *data = DRILL_BON_DATA(self);
    Player *player = &g_player;
    if (self->extraCollisionShapes == g_drillBonExtraCollisionShapes) {
        PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    } else {
        PlaceLiftedEntity((struct EntityBody *)self, 0, -64, 0);
    }
    liftedEntityRelease = GetLiftedEntityRelease(self);
    if (liftedEntityRelease != 0) {
        if (liftedEntityRelease == 1) {
            BuildOrientationFromVector(&throwVector, 0, -512, -1024);
            self->velocity.x = 0;
            self->velocity.y = (uint16_t)throwVector.y;
            self->velocity.z = (uint16_t)throwVector.z;
        } else {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->phase++;
        data->flags = (data->flags | DRILL_BON_FALLING) & 0x7f;
        self->airborne = 1;
        DrillBon_FallAfterThrow(self);
    }
}

/* 0x800EDB8C */
void DrillBon_Init(Actor *self)
{
    int life;
    uint32_t result;
    const EntityStats *stats;
    DrillBonData *data = (DrillBonData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = g_entityStats[self->type];
    life = stats[self->subtype].life << 5;
    self->collisionShape = &g_drillBonCollisionShape;
    self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hitData.hit.flags = 0;
    self->maxLife = life;
    self->life = life;
    data->drillHit.flags = 0;
    data->flags = 0;
    data->roamPoint = 0;
    data->status = 1;
    data->damageTaken = 0;
    self->position.components.y.parts.units = GetEntityFloorHeight(self) - 192;
    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
        self->position.components.y.parts.units;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
    self->spawn.settings.spawnSetting = 16;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 4, 0x22aaaa);
}

/* 0x801008C4 */
CollisionShape g_drillBonSaulKadaRuinsBVariant1CollisionShape = { -80, 80, -320, 140, -80, 80 };

/* 0x801008D0 */
CollisionCylinder g_drillBonSaulKadaRuinsBVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};
