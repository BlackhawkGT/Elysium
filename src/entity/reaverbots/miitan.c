#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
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
#include "hit_record.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "math_macros.h"
#include "miitan_callbacks.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "collision_functions.h"


/* 0x800FB4CC */
CollisionShape g_miitanCollisionShape = { -40, 40, -160, 0, -40, 40 };

/* 0x800F452C */
void Miitan_SpawnChildUnits(Model *self)
{
    MiitanData *data = MIITAN_DATA(self);
    Unit *unit;
    unsigned unitIndex;
    unitIndex = 1;
    do {
        if (data->childUnitIds[unitIndex] == 0) {
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 3;
                unit->spawnFlags |= 6;
                unit->type = 6;
                unit->variant = 1;
                unit->phase = 6;
                unit->subPhase = 0;
                unit->spawn.owner = (EntityBody *)self;
                unit->position.x = unitIndex != 0 ? 8 : -8;
                unit->position.y = -29;
                unit->position.z = -29;
                unit->extra.part = 0;
                data->childUnitIds[unitIndex] = unit->index;
            }
        }
    } while (unitIndex-- > 0);
}

/* 0x800F4600 */
void Miitan_RemoveLinkedUnits(Model *self)
{
    MiitanData *data;
    unsigned i;
    data = MIITAN_DATA(self);
    i = 1;
    do {
        if (data->childUnitIds[i] != 0) {
            RemoveUnit(GetEntityByHandle(data->childUnitIds[i]));
            data->childUnitIds[i] = 0;
        }
    } while (i-- > 0);
}

/* 0x800F3AFC */
void Miitan_Init(Model *self)
{
    MiitanData *data = MIITAN_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    uint32_t random;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(data, &self->data.words[3]);
    self->collisionShape = &g_miitanCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    stats = VariantStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->velocity.y = 0;
    self->turnSpeed = 4;
    self->turnAcceleration = 0;
    self->maxLife = life;
    self->life = life;
    data->flags |= MIITAN_UNSEEN;
    data->baseHeight = self->position.components.y.parts.units;
    random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    g_randomSeed = random;
    data->bobPhase = random & 0x3f;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)self->index, 1);
}

/* 0x800F47DC */
uint32_t Miitan_MoveWithCollision(Model *self)
{
    uint16_t floorHeight;
    uint32_t collision;

    collision = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    if ((int)collision < 0) {
        collision = ResolveEntityMapCollision((EntityBody *)self, 2);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        } else {
            if (collision & COLLISION_FLOOR) {
                floorHeight = GetEntityFloorHeight(self);
                self->position.components.y.parts.units = floorHeight;
                self->velocity.y = 0;
            }
            if (self->mapCollision & COLLISION_WALL) {
                self->velocity.z = 0;
            }
        }
    }
    return 0;
}

/* 0x800F46E0 */
void Miitan_AddHitSphere(Model *self)
{
    int outOfRange;
    uint32_t outOfRangeFlag;
    uint32_t hitFlags;
    ShortVector hitCenter;
    MiitanData *data = MIITAN_DATA(self);

    outOfRangeFlag = 0;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units;
    hitCenter.z = self->position.components.z.parts.units;
    data->hit.x = (uint16_t)hitCenter.x;
    data->hit.z = (uint16_t)hitCenter.z;
    data->hit.flags = 0;
    if ((data->flags & MIITAN_UNSEEN) != 0) {
        outOfRange = CheckOutsideViewOrRange((struct EntityBody *)&g_player, (struct EntityBody *)self, 512, 2560);
        if (outOfRange == 0) {
            data->flags &= ~MIITAN_UNSEEN;
        } else {
            outOfRangeFlag = HIT_NO_LOCK_ON;
        }
    }
    hitFlags = outOfRangeFlag | HIT_CLASS_ENEMY;
    AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | hitFlags | 0xa,
                 g_entityVariantStats[self->type]->contactDamage | HIT_BODY);
}

/* 0x800F41C0 */
void Miitan_FlashAndSelfDestruct(Model *self)
{
    MiitanData *data = MIITAN_DATA(self);
    uint8_t glow;
    glow = (data->extra.timerLow & 7) < 4 ? 24 : 31;
    self->tint = glow | 0x4200;
    self->velocity.z -= 32;
    if (self->velocity.z < 32)
        self->velocity.z = 32;
    switch (self->phase) {
        case 0:
            if ((data->extra.timer & 7) == 0)
                PlaySoundAt(SOUND_MIITAN_BEEP, &self->position.coordinates);
            if (data->extra.timer++ > 30)
                self->phase++;
            break;
        case 1:
            self->state = 2;
            self->step = 1;
            break;
    }
}

/* 0x800F3CE0 */
void Miitan_Stop(Model *self)
{
    self->velocity.z = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.x = 0;
    self->step = 1;
}

/* 0x800F3A30 */
void UpdateMiitan(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_miitanStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        Miitan_MoveWithCollision(self);
        Miitan_AddHitSphere(self);
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800F4668 */
int Miitan_IsPlayerNear(Model *self)
{
    Player *player = &g_player;
    int result;
    result = 0;
    if (((player->position.components.y.parts.units - self->position.components.y.parts.units < 0)
             ? self->position.components.y.parts.units - player->position.components.y.parts.units
             : player->position.components.y.parts.units - self->position.components.y.parts.units) <= 320 &&
        CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)player, 1280, 1536) == 0) {
        result = 1;
    }
    return result;
}

/* 0x800F3C00 */
void Miitan_RunStep(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int result;
    MiitanData *data = MIITAN_DATA(self);

    result = Miitan_TakeDamage(self);
    if (result == 2) {
        self->state = result;
        self->step = 0;
        return;
    }
    g_miitanHuntSteps[self->step](self);
    self->position.components.y.parts.units = data->baseHeight;
    MoveEntityLocal((EntityBody *)self, 0, -self->velocity.y, -self->velocity.z);
    data->baseHeight = self->position.components.y.parts.units;
    self->position.components.y.parts.units = data->baseHeight + (g_sinTable64[data->bobPhase++] * 32 >> 12);
    data->bobPhase &= 0x3F;
}

/* 0x800F3E54 */
void Miitan_ChasePlayer(Model *self)
{
    uint16_t nearbyLink;
    Player *player;
    MiitanData *data;
    EntityBody *other;
    int targetDistance;
    int turn;
    EntityPosition target;
    player = &g_player;
    data = MIITAN_DATA(self);
    nearbyLink = 0;
    target.x.value = player->partPositions[0].x * 65536;
    target.y.value = player->partPositions[0].y * 65536;
    target.z.value = player->partPositions[0].z * 65536;
    targetDistance = GetDistance3D(&self->position.coordinates, &target);
    if (self->subPhase != 0) {
        self->subPhase = 0;
    } else {
        self->velocity.z = (uint16_t)NEXT_RANDOM2() % 128 + 128;
        if (FindEntityInNearbyCells((EntityBody *)self, &nearbyLink, 1) != 0 && (nearbyLink & 0x4000) != 0) {
            other = (EntityBody *)GetEntityFromLink(nearbyLink);
            if (self->type == other->type) {
                if (other->step == 2) {
                    if (targetDistance <= GetDistance3D(&other->position.coordinates, &target)) {
                        other->velocity.z = (uint16_t)NEXT_RANDOM2() % 64;
                    } else {
                        self->velocity.z = (uint16_t)NEXT_RANDOM2() % 64;
                    }
                    other->subPhase = 1;
                }
            }
        }
    }
    if (targetDistance <= 150) {
        self->step = 3;
        data->extra.timer = 0;
        return;
    }
    if (targetDistance <= 2048) {
        data->extra.timer = 0;
        self->phase = 0;
        TurnEntityToward((struct EntityBody *)self,
                         GetHeadingTo(&player->position.coordinates, &self->position.coordinates), 48);
        if (ABS(target.y.parts.units - self->position.components.y.parts.units) > 32) {
            if (target.y.parts.units - self->position.components.y.parts.units > 0) {
                self->velocity.y = -48;
                return;
            }
            self->velocity.y = 48;
            return;
        }
        self->velocity.y = 0;
        return;
    }
    data->extra.timer++;
    if (self->phase % 3 == 0) {
        self->velocity.z = 0;
        if (ABS((int16_t)self->turnAcceleration) > 384) {
            self->turnSpeed = -self->turnSpeed;
        }
        turn = self->turnSpeed * 8;
        self->rotation.heading += turn;
        self->turnAcceleration += turn;
        if (abs((int16_t)self->turnAcceleration) < turn) {
            self->phase++;
        }
    } else {
        self->velocity.z = 256;
        if ((data->extra.timer & 0xf) == 0) {
            self->phase++;
        }
    }
    if (data->extra.timer > 180) {
        self->step = 4;
        self->phase = 0;
    }
}

/* 0x800F0278 */
void Miitan_Explode(Model *self)
{
    uint16_t explosionDamage;
    EntityStats *stats;
    EntityStats *variantStats;
    Model *explosion;
    int explosionSize;
    explosionSize = 256;
    switch (self->step) {
        case 0:
            explosionSize = 192;
            stats = g_entityVariantStats[self->type];
            explosionDamage = stats->shotDamage;
            variantStats = &stats[self->variant];
            DropPickups(&self->position.coordinates, variantStats->dropTable);
            CountEnemyDefeat();
            break;
        case 1:
            explosionDamage = g_entityVariantStats[self->type]->attackDamage;
            break;
        default:
            RemoveModel(self);
            return;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->spawnFlags |= 2;
        explosion->variant = 0;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = explosionSize;
        explosion->spawn.values.spawnValue2 = explosionDamage;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->spawnFlags |= 2;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = explosionSize * 2;
        explosion->spawn.values.spawnValue2 = explosionDamage * 2;
    }
    RemoveModel(self);
}

/* 0x800F3CFC */
/* This halfword of the actor's data holds a heading here and a timer in later states. */
void Miitan_LookAround(Model *self)
{
    MiitanData *data = MIITAN_DATA(self);
    EntityBody *player = (EntityBody *)&g_player;
    int playerNear;
    short swing;

    self->velocity.z = 0;
    playerNear = Miitan_IsPlayerNear(self);
    switch (self->phase) {
        case 0:
            swing = self->turnAcceleration;
            if ((swing < 0 ? -swing : swing) > 256) {
                self->turnSpeed = -self->turnSpeed;
            }
            self->rotation.heading += self->turnSpeed;
            self->turnAcceleration += self->turnSpeed;
            if ((data->flags & MIITAN_WAS_HIT) != 0) {
                self->phase = 1;
                data->extra.timer = (short)GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, data->extra.timer, 48);
                Miitan_SpawnChildUnits(self);
            }
            break;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->extra.timer, 48) <= 48) {
                playerNear = 1;
            }
            break;
    }
    if (playerNear == 0) {
        return;
    }
    self->step = 2;
    self->phase = 0;
    data->extra.timer = 0;
    Miitan_SpawnChildUnits(self);
}

/* 0x800F4884 */
int Miitan_TakeDamage(Model *self)
{
    int died;
    uint32_t damage;
    MiitanData *data = MIITAN_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if ((damage != 0) && ((data->hit.flags & (HIT_FROM_PLAYER | HIT_BODY)) != 0)) {
        self->tint = ENTITY_TINT_FLASH;
        data->flags |= MIITAN_WAS_HIT;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}

/* 0x800F42AC */
void Miitan_ReturnToHoverHeight(Model *self)
{
    short floorHeight;
    int playerNear;
    MiitanData *data = MIITAN_DATA(self);
    self->velocity.z = 0;
    switch (self->phase) {
        case 0:
            data->flags &= ~MIITAN_WAS_HIT;
            self->phase++;
            Miitan_RemoveLinkedUnits(self);
            floorHeight = GetEntityFloorHeight(self);
            self->travelHeadingData.targetHeight = floorHeight - 384;
        case 1:
            if (data->baseHeight <= self->travelHeadingData.targetHeight) {
                self->velocity.y = 0;
                self->phase++;
            } else {
                self->velocity.y = 48;
            }
            break;
        case 2:
            self->step = 0;
            self->phase = 0;
            break;
    }
    if ((data->flags & MIITAN_WAS_HIT) != 0) {
        self->step = 1;
        self->phase = 0;
    }
    playerNear = Miitan_IsPlayerNear(self);
    if (playerNear != 0) {
        self->step = 2;
        self->phase = 0;
        data->extra.timer = 0;
        Miitan_SpawnChildUnits(self);
    }
}
