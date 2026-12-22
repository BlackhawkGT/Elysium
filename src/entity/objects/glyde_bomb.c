#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_bomb.h"
#include "hit_record.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F70F8 */
void GlydeBomb_Carried(Model *self)
{
    Player *player = &g_player;
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    uint32_t result;
    LongVectorHalves throwVelocity;
    if (self->phase == 0) {
        data->flags = 0xd;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -20, 0);
    result = GetLiftedEntityRelease(self);
    if (result != 0) {
        if (result == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
            data->flags = 3;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->flags = 1;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        FallAndBounceGlydeBomb(self);
    }
}

/* 0x800F6AA8 */
void UpdateGlydeBomb(Model *self)
{
    EntityStats *stats;
    GlydeBombData *data;
    RecoveredShortVector3 center;
    stats = g_entityVariantStats[self->type] + self->variant;
    data = GLYDE_BOMB_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeBombStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((data->status & 8) != 0) {
            if (GetDistance3D(&self->position.coordinates, &g_player.position.coordinates) > g_drawDistance * 4) {
                RemoveModel(self);
                return;
            }
        }
        if (self->position.components.y.parts.units > g_drawDistance * 4) {
            RemoveModel(self);
            return;
        }
        if (data->landed != 0) {
            if (--data->fuse < 90 && (data->fuse & 1) != 0) {
                self->tint = 0x1f;
                if (data->fuse % 3 == 0) {
                    PlaySoundAt(SOUND_GLYDE_BOMB_FUSE_TICK, &self->position.coordinates);
                }
            }
            if (data->fuse < 0) {
                data->landed = 0;
                ENTITY_START_STATE(self, 4);
            }
        }
        if ((data->flags & GLYDE_BOMB_NO_HIT_SPHERE) == 0) {
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            data->hit.flags = 0;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            if ((data->flags & GLYDE_BOMB_THROWN) == 0) {
                AddHitSphere(&center.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x40000a),
                             stats->contactDamage | (HIT_ATTACK | HIT_NO_DANGER_WARNING));
            } else {
                AddHitSphere(&center.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x20000a),
                             stats->contactDamage | HIT_FROM_PLAYER);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 32, 256, 0);
        }
    }
}

/* 0x800F72F8 */
void GlydeBomb_Explode(Model *self)
{
    Player *player = &g_player;
    int damage;
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    Model *explosion;
    ShortVector playerSpot;
    if (self->step == 0) {
        damage = g_entityVariantStats[self->type][self->variant].attackDamage;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->spawnFlags |= 2;
            explosion->type = 7;
            explosion->variant = 0;
            explosion->position.coordinates = self->position.coordinates;
            explosion->spawn.values.spawnValue = 256;
            explosion->spawn.values.spawnValue2 = damage;
        }
        if ((data->flags & GLYDE_BOMB_CARRIED) != 0) {
            playerSpot.x = player->position.components.x.parts.units;
            playerSpot.y = player->position.components.y.parts.units - 100;
            playerSpot.z = player->position.components.z.parts.units;
            AddHitSphere(&playerSpot.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400020),
                         damage | (HIT_NO_DANGER_WARNING | HIT_ATTACK));
        }
        self->step = 1;
        self->flags &= ~ENTITY_VISIBLE;
        return;
    }
    RemoveModel(self);
}

/* 0x800F6EA8 */
void GlydeBomb_BounceToRest(Model *self)
{
    uint32_t hit;
    int damage;
    hit = GLYDE_BOMB_DATA(self)->hit.flags;
    damage = hit & HIT_DAMAGE;
    if ((damage != 0 && (hit & HIT_FROM_PLAYER) != 0 &&
         (self->tint = ENTITY_TINT_FLASH, AddEntityLife(self, -damage) != 0)) ||
        (hit & (HIT_BODY | HIT_TOUCH)) != 0) {
        ENTITY_START_STATE(self, 4);
        GlydeBomb_Explode(self);
        return;
    }
    if (self->phase == 0) {
        GLYDE_BOMB_DATA(self)->flags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    if (MoveAndBounceGlydeBomb(self, self->rotation.heading) != 0) {
        PlaySoundAt(SOUND_GLYDE_BOMB_BOUNCE, &self->position.coordinates);
        if (self->subPhase < 2) {
            NEXT_RANDOM2();
            self->rotation.heading += ((g_randomSeed & 0x31) - 16) * 2;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->airborne = 1;
            self->velocity.y += self->acceleration.y;
            self->subPhase++;
        } else {
            self->airborne = 0;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    self->rotation.pitch += 256;
}

/* 0x800F70B8 */
void GlydeBomb_CarriedOrThrown(Model *self)
{
    if (self->step == 0) {
        GlydeBomb_Carried(self);
    } else {
        FallAndBounceGlydeBomb(self);
    }
}

/* 0x800F72AC */
void GlydeBomb_WaitForReleaseSignal(Model *self)
{
    if (self->step == 0) {
        GLYDE_BOMB_DATA(self)->flags = 4;
        self->step = 1;
    }
    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 1:
            ENTITY_START_STATE(self, 1);
            break;
        case 2:
            ENTITY_START_STATE(self, 4);
            break;
    }
}

/* 0x800F71F0 */
void FallAndBounceGlydeBomb(Model *self)
{
    int bounced;
    if ((GLYDE_BOMB_DATA(self)->hit.flags & (HIT_BODY | HIT_TOUCH)) != 0) {
        ENTITY_START_STATE(self, 4);
        GlydeBomb_Explode(self);
        return;
    }
    self->rotation.pitch += 256;
    bounced = MoveAndBounceGlydeBomb(self, self->rotation.heading);
    if (bounced != 0) {
        if (self->phase == 0) {
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        } else {
            self->airborne = 0;
            ENTITY_START_STATE(self, 0x101); /* State 1, step 1. */
        }
    }
    CheckGlydeBombMapCollision(self);
}

/* 0x800F7438 */
int MoveAndBounceGlydeBomb(Model *self, int angle)
{
    if (GLYDE_BOMB_DATA(self)->status & 2) {
        self->velocity.y = -self->velocity.y >> 2;
        self->velocity.z >>= 2;
        self->rotation.pitch = 0;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, angle, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 2048) {
        self->velocity.y = 2048;
    }
    return 0;
}

/* 0x800F74E0 */
int CheckGlydeBombMapCollision(Model *self)
{
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    uint32_t testedCollision;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    data->status = 0;
    testedCollision = TestEntityMapCollision(self);
    if (testedCollision & COLLISION_OFF_MAP) {
        data->status |= 8;
    }
    if ((int32_t)testedCollision < 0) {
        uint32_t collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if (collision & COLLISION_WALL) {
            data->status = 1;
        }
        if ((data->flags & GLYDE_BOMB_BOUNCES) && ReflectAnglesOnCollision(&self->rotation, collision)) {
            data->status |= 2;
        }
    }
    return 0;
}

extern CollisionShape g_glydeBombCollisionShape;

/* 0x800F700C */
void GlydeBomb_RestAndStartFuse(Model *self)
{
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    uint32_t hit;
    unsigned damage;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && (hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(int)damage) != 0) {
            ENTITY_START_STATE(self, 4);
            GlydeBomb_Explode(self);
            return;
        }
    }
    if (self->phase == 0) {
        data->flags = 4;
        if (data->landed == 0) {
            data->landed = 1;
            data->fuse = 150;
        }
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800F6D64 */
void GlydeBomb_Init(Model *self)
{
    EntityStats *stats;
    unsigned life;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;

    stats = g_entityVariantStats[self->type];
    life = stats[self->variant].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_glydeBombCollisionShape;
    self->extraCollisionShapes = g_glydeBombExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->acceleration.y = 64;
    if (self->variant == 0) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F6E38 */
void GlydeBomb_RunDroppedSteps(Model *self)
{
    g_glydeBombDroppedSteps[self->step](self);
    CheckGlydeBombMapCollision(self);
    if (TryPlayerLiftEntity(self, 0)) {
        ENTITY_START_STATE(self, 2);
        GLYDE_BOMB_DATA(self)->flags |= GLYDE_BOMB_NO_HIT_SPHERE | GLYDE_BOMB_CARRIED;
    }
}
