#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "menu_data.h"
#include "message_window_views.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "entity_stats.h"
#include "golbesh_debris.h"
#include "life_and_energy.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "scene_event_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
int Golbesh_CheckOutOfRange();
void Golbesh_PickAnimation();


typedef union RotationOutput {
    LongVector vector;
    struct {
        uint16_t x, xHigh;
        uint16_t y, yHigh;
        uint16_t z, zHigh;
        uint16_t pad, padHigh;
    } halves;
} RotationOutput;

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

/* 0x800EB178 */
void Golbesh_Carried(Actor *self)
{
    uint16_t playerHeading;
    uint32_t release;
    RotationOutput throwVelocity;
    Player *player = &g_player;
    GOLBESH_DATA(self)->bounce = 0;
    if (self->phase == 0) {
        self->animation = 25;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -192, -512);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y;
            self->velocity.z = throwVelocity.halves.z;
            Golbesh_SetLowModeBits(self, 0xb);
        } else {
            self->velocity.y = -384;
            self->velocity.z = -256;
            Golbesh_SetLowModeBits(self, 7);
        }
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->acceleration.y = 64;
        self->rotation.pitch = -1152;
        playerHeading = player->rotation.heading;
        self->airborne = 1;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.heading = playerHeading;
        self->moveHeading = playerHeading;
        self->position.components.y.parts.units -= 96;
        Golbesh_BounceAfterThrow(self);
    }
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

/* 0x800EB5F0 */
void Golbesh_FlashAndExplode(Actor *self)
{
    PartPosition *partPosition;
    PartPosition *bodyPosition;
    Model *explosion;
    GolbeshData *data = GOLBESH_DATA(self);
    EntityStats *stats;
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->phase) {
        case 0:
            data->loopsLeft = 30;
            bodyPosition = GetModelPartPosition(self, 0);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = bodyPosition->x;
                explosion->position.components.y.parts.units = bodyPosition->y;
                explosion->position.components.z.parts.units = bodyPosition->z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x1e;
            }
            CountEnemyDefeat();
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((data->loopsLeft & 1) != 0) {
                self->tint = 0x421f;
            }
            if (--data->loopsLeft == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if ((data->mode & 0x40) == 0) {
                partPosition = GetModelPartPosition(self, 3);
                Golbesh_SpawnBouncingDebris(self, partPosition);
            }
            stats = g_entityStats[self->type] + self->statsRow;
            DropPickups(&self->position.coordinates, stats->dropTable);
            RemoveActor(self);
            return;
    }
    if ((signed char)data->loopsLeft < 15) {
        data->mode |= GOLBESH_STARTED;
    }
}

/* 0x800EB9E4 */
uint32_t Golbesh_TakeDamage(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    uint16_t *tint = (uint16_t *)&self->tint;
    uint32_t hit;
    uint32_t result;
    result = 0;
    hit = data->secondHit.flags;
    if ((hit & HIT_HEAVY) != 0) {
        return 2;
    }
    hit = data->hit.flags;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        *tint = ENTITY_TINT_FLASH;
        result = 1;
        data->targetHeading = data->hitHeading;
        if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)) != 0) {
            result = 3;
        }
    }
    return result;
}

/* 0x800E9880 */
void Golbesh_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t landed;
    if (((data->hit.flags & HIT_BODY) != 0) && (0 <= self->life)) {
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        self->life = -1;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
    }
    landed = Golbesh_FallAndBounce(self, (int)(int16_t)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            self->animation = 2;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        } else {
            if (self->life >= 0) {
                if (data->mode != 4) {
                    data->mode = 0;
                }
                ENTITY_START_STATE(self, 1);
                /* This copy uses the jumping Horokko's mode table. */
                SetStateFromVariantA(self);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Golbesh_MoveWithCollisionAndBody(self);
}

/* 0x801076BC */
uint8_t g_golbeshModelVariants[8] = {
    1, 1, 1, 1, 2, 0, 0, 0,
};

/* 0x80107694 */
CollisionShape g_golbeshCollisionShape = { -32, 32, -32, 0, -32, 32 };
