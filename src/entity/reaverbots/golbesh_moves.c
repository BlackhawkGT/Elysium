#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_debris.h"
#include "golbesh_horokko.h"
#include "life_and_energy.h"
#include "menu_data.h"
#include "message_window_views.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_event_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
int Golbesh_CheckOutOfRange();
void Golbesh_PickAnimation();


/* 0x800E9C20 */
void Golbesh_Init(Actor *self)
{
    int life;
    uint32_t result;
    GolbeshData *data = GOLBESH_DATA(self);
    result = AttachEntityModelVariant(self, g_golbeshModelVariants + self->statsRow);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 5;
    self->previousAnimation = ANIMATION_NONE;
    self->spawn.settings.spawnSetting4 = 0;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_golbeshCollisionShape;
    self->extraCollisionShapes = g_golbeshExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->mode |= GOLBESH_STARTED;
    self->spawn.settings.spawnSetting4 = 0;
    self->parts[3].display &= ~PART_HIDDEN;
    self->parts[11].display |= PART_HIDDEN;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EA0B0 */
void Golbesh_ChooseMoveByDistance(Actor *self)
{
    int playerDistance;
    GolbeshData *data = GOLBESH_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        Golbesh_PickAnimation(self);
        ENTITY_RESET_PHASE(self);
        Golbesh_SetLowModeBits(self, 0);
        data->canTurn = 1;
    }
    playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
    if (900 < playerDistance) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if (playerDistance < 1000) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    Golbesh_RaiseGuardIfShotAt(self);
    Golbesh_CheckOutOfRange(self);
}

/* 0x801076BC */
uint8_t g_golbeshModelVariants[8] = {
    1, 1, 1, 1, 2, 0, 0, 0,
};

/* 0x80107694 */
CollisionShape g_golbeshCollisionShape = { -32, 32, -32, 0, -32, 32 };
