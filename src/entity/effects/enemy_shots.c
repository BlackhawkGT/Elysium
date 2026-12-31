#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "damaging_particle_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "galgalfummi_bubble.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gas_cloud_states.h"
#include "geetz_wingtip_trail_work.h"
#include "gray_particle_colors.h"
#include "hit_record.h"
#include "libgpu.h"
#include "long_vector_views.h"
#include "main_resource_sound_dispatch.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "object_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include <INLINE_C.H>

/* 0x80104D30 */
CollisionShape g_straightBulletCollisionShape = { -8, 8, -8, 8, -8, 8 };

extern SceneObjectFunc g_damagingParticlesStates[];

extern SceneObjectFunc g_bolaShotStates[];

/* 0x80106E74 */
CollisionShape g_galgalfummiBubbleCollisionShape = { -8, 8, -8, 8, -8, 8 };

void BolaShotSpinTrail_DrawAndFade(SmallEntity *self);
extern SmallEntityFunc g_bolaShotSpinTrailStates[];

/* 0x800FDBE0 */
void UpdateGalgalfummiBubble(SceneObject *self)
{
    g_galgalfummiBubbleStates[self->state](self);
    self->position.components.y.parts.units -= 256;
    AddShadow((EntityBody *)self, 48, 256, 0);
    self->position.components.y.parts.units += 256;
}

/* 0x800F2544 */
void UpdateDamagingParticles(SceneObject *self)
{
    DamagingParticleWork *data = (DamagingParticleWork *)&self->matrix;
    DamagingParticle *particle;
    EffectSprite *packet;
    unsigned int k;
    int turnAmount;
    int verticalSpeed;
    uint32_t left;
    uint32_t right;
    uint32_t shade;
    int textureTop = 0x40;
    int textureBottom = 0x5f;
    switch (self->step) {
        case 0:
            particle = &data->particles[data->activeCount++];
            particle->state = 1;
            particle->position.x = self->position.components.x.parts.units;
            particle->position.y = self->position.components.y.parts.units;
            particle->position.z = self->position.components.z.parts.units;
            particle->heading = self->rotation.heading;
            particle->size = 16;
            particle->textureU = 0;
            particle->shade = 240;
            particle->verticalSpeed = -16;
            particle->forwardSpeed = -512;
            if (data->activeCount == 3) {
                self->step = 1;
            }
            break;
        case 1:
            if (data->activeCount == 0) {
                RemoveObject(self);
                return;
            }
            break;
    }
    particle = data->particles;
    packet = (EffectSprite *)g_nextEffectPacket;
    k = 2;
    do {
        if (particle->state != 0) {
            if (particle->size > 96) {
                particle->verticalSpeed += 16;
                particle->forwardSpeed += 4;
            }
            if (particle->size > 64 && particle->shade > 23) {
                particle->shade -= 24;
            }
            if (particle->state == 1 && (particle->hit.flags & HIT_BODY)) {
                turnAmount = (NEXT_RANDOM2() & 0xf) * 4 + 512;
                particle->heading += turnAmount * ((NEXT_RANDOM2() & 2) - 1);
                verticalSpeed = (NEXT_RANDOM2() & 0xf) * 4 + 192;
                particle->verticalSpeed = verticalSpeed * g_particleDriftDirections[NEXT_RANDOM2() & 3];
                particle->state = 2;
            }
            MoveShortPositionAtHeading(&particle->position.x, particle->heading, 0, particle->verticalSpeed,
                                       particle->forwardSpeed);
            if ((particle->size += 8) > 128) {
                particle->state = 0;
                data->activeCount--;
                particle++;
                continue;
            }
            particle->hit.flags = 0;
            particle->hit.x = self->position.components.x.parts.units;
            particle->hit.z = self->position.components.z.parts.units;
            if (particle->state == 1) {
                AddHitSphere(&particle->position.x, &particle->hit,
                             ((uint32_t)self->index << 24) | HIT_ARMOR | (particle->size >> 2), HIT_TOUCH | HIT_WATER);
            }
            shade = particle->shade;
            left = particle->textureU;
            right = left + 31;
            particle->textureU += 0x20;
            shade = shade | shade << 8 | shade << 16;
            packet->colorCode = shade | 0x2e000000;
            packet->xy = ((uint32_t)(uint16_t)particle->position.y << 16) | (uint16_t)particle->position.x;
            packet->z = (uint16_t)particle->position.z;
            packet->uv0Clut = (textureTop << 8) | 0x7c920000 | left;
            packet->uv1Tpage = (textureTop << 8) | 0x2f0000 | right;
            packet->uv2 = (textureBottom << 8) | left;
            packet->uv3 = (textureBottom << 8) | right;
            packet->sizeAngle = particle->size;
            packet->x3y3 = 0;
            FIEffectPlace(packet, (int)(particle - data->particles), 0); /* frame interpolation */
            packet++;
        }
        particle++;
    } while (k-- > 0);
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F24D0 */
void DamagingParticles_Init(SceneObject *self)
{
    self->life = 1;
    self->maxLife = 1;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_damagingParticlesCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    ZeroWordRange(&self->matrix, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    UpdateDamagingParticles(self);
}

/* 0x800F1C90 */
void BazookaRocket_FlyAndHit(SceneObject *self)
{
    EntityStats *stats;
    BazookaRocketData *data;
    Unit *smoke;
    int hit, texU, texRight;
    uint32_t *packet;
    PaddedPoint a, b;
    data = BAZOOKA_ROCKET_DATA(self);
    stats = &g_entityStats[0x2d][1];
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, -768);
    self->velocity.y += 4;
    hit = TestEntityMapCollision(self);
    if (hit < 0 || --data->lifetime == 0 || (data->hit.flags & (HIT_TOUCH | HIT_BODY))) {
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units, self->position.components.y.parts.units,
                                 self->position.components.z.parts.units);
        if (hit < 0)
            QueueMapPieceHit(hit, stats->attackDamage);
        RemoveObject(self);
        return;
    }
    a.x = self->position.components.x.parts.units;
    a.y = self->position.components.y.parts.units;
    a.z = self->position.components.z.parts.units;
    b.x = self->previousPosition.x.parts.units;
    b.y = self->previousPosition.y.parts.units;
    b.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddHitCapsule(&a.x, 5, &b.x, 5, &data->hit, (uint32_t)self->index << 24 | 0x601000, stats->attackDamage | 0x180000);
    packet = g_nextEffectPacket;
    packet[1] = 0x2c808080;
    packet[2] = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                (self->position.components.x.parts.units & 0xffff);
    packet[4] = self->position.components.z.parts.units & 0xffff;
    packet[3] = 0x7c1180e0;
    packet[5] = 0x2f80ff;
    packet[7] = 0x9fe0;
    packet[9] = 0x9fff;
    packet[6] = 0x10;
    packet[8] = 0;
    packet += 10;
    texU = data->frame << 5;
    texRight = texU + 0x9f;
    a.x = (self->previousPosition.x.parts.units - self->position.components.x.parts.units) >> 1;
    a.y = (self->previousPosition.y.parts.units - self->position.components.y.parts.units) >> 1;
    a.z = (self->previousPosition.z.parts.units - self->position.components.z.parts.units) >> 1;
    b.x = self->position.components.x.parts.units + a.x;
    b.y = self->position.components.y.parts.units + a.y;
    b.z = self->position.components.z.parts.units + a.z;
    packet[1] = 0x2e808080;
    packet[2] = ((uint32_t)(uint16_t)b.y << 16) | (b.x & 0xffff);
    packet[4] = b.z & 0xffff;
    packet[3] = (texU + 0x80) | 0x7d13e000;
    packet[5] = texRight | 0x2fe000;
    packet[7] = (texU + 0x80) | 0xff00;
    packet[9] = texRight | 0xff00;
    packet[6] = 0x20;
    packet[8] = 0;
    data->frame = (data->frame + 1) & 3;
    g_nextEffectPacket = packet + 10;

    smoke = CreateCommonUnit();
    if (smoke != 0) {
        smoke->flags = 3;
        smoke->type = 0;
        smoke->variant = 8;
        smoke->spawnFlags |= 2;
        *(PaddedPoint *)&smoke->position = b;
        smoke->spawn.values.spawnValue = 40;
    }
}

/* 0x800F1BF4 */
void BazookaRocket_Init(SceneObject *self)
{
    BazookaRocketData *data = BAZOOKA_ROCKET_DATA(self);
    self->life = 1;
    self->maxLife = 1;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->velocity.y = -112;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_bazookaRocketCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->lifetime = 120;
    PlaySoundAt(SOUND_BAZOOKA_ROCKET_LAUNCH, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
    BazookaRocket_FlyAndHit(self);
}

/* The sprite width also supplies its texture coordinates. */
/* 0x800FB7D0 */
void ExplosivePod_DrawSprite(SceneObject *self)
{
    short width;
    short height;
    uint32_t *packet;
    uint32_t z;
    short position[3];
    if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
        width = 23;
        height = 20;
    } else {
        width = 31;
        height = 40;
    }
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    packet = (uint32_t *)g_nextEffectPacket;
    packet[1] = 0x2c808080;
    packet[2] = (uint16_t)position[0] | (uint32_t)(uint16_t)position[1] << 16;
    if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
        packet[3] = 0x7cd18000;
    } else {
        packet[3] = 0x3c388000;
    }
    z = (uint16_t)position[2];
    packet[5] = width | 0xe8000;
    packet[6] = height;
    packet[7] = (width + 0x80) << 8;
    packet[8] = 0;
    packet[9] = width | ((width + 0x80) << 8);
    packet[4] = z;
    packet += 10;
    g_nextEffectPacket = packet;
}

/* 0x800F64E8 */
void ReplaceObjectWithStageUnit(SceneObject *self, unsigned type)
{
    Unit *unit = CreateStageUnit();
    if (unit) {
        unit->flags = 3;
        unit->type = 7;
        unit->spawnFlags |= SPAWN_LATE_UPDATE;
        unit->variant = (uint8_t)type;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = ((self->variant & 3) << 6) + 128;
    }
    RemoveObject(self);
}

/* 0x800F6458 */
void ReplaceObjectWithCommonUnit(SceneObject *self, uint8_t kind)
{
    Unit *unit = CreateCommonUnit();
    if (unit) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = kind;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = 16 * (self->variant & 3) + 128;
        unit->spawn.settings.spawnSetting3 = 1;
    }
    RemoveObject(self);
}

/* 0x800FDF00 */
void GalgalfummiBubble_FadeOutAndRemove(SceneObject *self)
{
    GalgalfummiBubbleData *data = (GalgalfummiBubbleData *)&self->data;
    if (!data->frame)
        PlaySoundAt(SOUND_SMALL_EXPLOSION, &self->position.coordinates);
    ++data->frame;
    data->spin += 32;
    QueueFadingSpriteAtObject(self);
    if (data->frame >= 7)
        RemoveObject(self);
}

/* 0x800FB578 */
void ExplosivePod_Init(SceneObject *self)
{
    ShotHitData *data = (ShotHitData *)&self->data;
    data->hit.flags = 0;
    ExplosivePod_DrawSprite(self);
    data->timer = 100;
    self->collisionShape = &g_explosivePodCollisionShape;
    self->state = 1;
}

/* 0x800FB758 */
void ExplosivePod_Burst(SceneObject *self)
{
    Unit *unit = CreateCommonUnit();
    if (unit) {
        unit->flags = 1;
        unit->type = 0;
        unit->variant = 0;
        unit->spawnFlags |= 2;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = 128;
    }
    RemoveObject(self);
}

/* 0x800F1B78 */
void UpdateBazookaRocket(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_bazookaRocketStates[self->state](self);
}

/* 0x800FD5B0 */
int MoveAndReportWallFloorHits(SceneObject *self)
{
    int result = 0, mapHits;
    if (TestEntityMapCollision(self) < 0) {
        mapHits = MoveEntityWithMapCollision((EntityBody *)self);
        if (mapHits < 0)
            self->position.coordinates = self->previousPosition;
        if (mapHits & COLLISION_WALL)
            result = 1;
        if (mapHits & (COLLISION_FLOOR | COLLISION_CEILING))
            result |= 2;
    }
    return result;
}

/* 0x800F8E54 */
uint32_t StraightBullet_LaunchMissile(SceneObject *self, uint32_t *hit)
{
    short speed;
    uint16_t power;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    *hit = 0;
    power = self->variant & 0xc;
    speed = (short)(-1792 - power * 64);
    self->velocity.z = speed;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->previousPosition = self->position.coordinates;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    { /* original stack */
        int matrix[8] = {0x1000, 0, 0x1000, 0, 0x1000, 0, 0, 0};
        RotMatrixYXZ((SVECTOR *)&self->rotation, (MATRIX *)matrix);
        ORIGINAL_STACK(0x1F800348) = (uint32_t)matrix[4];
        ORIGINAL_STACK(0x1F800350) = (uint32_t)matrix[6];
    } /* end of original stack */
    self->collisionShape = &g_straightBulletCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_MISSILE_LAUNCH, &self->position.coordinates);
    self->state++;
    QueueSpriteAtObject(self);
    return 0;
}

/* 0x800F8D40 */
void UpdateStraightBullet(SceneObject *self)
{
    int result;
    uint32_t collision;
    result = g_straightBulletStates[self->state](self, (uint32_t *)&self->data);
    switch (result) {
        case 0:
            AS_ORIGINAL_STACK_WRITER(WRITER_STRAIGHT_BULLET, collision = TestEntityMapCollision(self)); /* original stack */
            if ((int)collision < 0) {
                QueueMapPieceHit(collision, (uint32_t)(uint16_t)self->spawn.values.spawnValue2 << 4);
                AS_ORIGINAL_STACK_WRITER(WRITER_STRAIGHT_BULLET, MoveEntityWithMapCollision((EntityBody *)self)); /* original stack */
                ReplaceObjectWithStageUnit(self, 0);
                return;
            }
            if ((self->variant & 0x80) == 0) {
                QueueCollisionBody(self);
                return;
            }
            break;
        case 1:
            ReplaceObjectWithCommonUnit(self, 0);
            return;
        case 2:
            ReplaceObjectWithStageUnit(self, 1);
            return;
        case 3:
            RemoveObject(self);
    }
}

/* 0x800FB53C */
void UpdateExplosivePod(SceneObject *self)
{
    ENTITY_HANDLER(self, g_explosivePodStates, state)(self);
}

/* 0x800FB5C8 */
void ExplosivePod_FallAndHit(SceneObject *self)
{
    ShotHitData *data;
    int collision;
    int size;
    uint32_t hitKind;
    uint32_t hitSphere;
    uint32_t indexBits;
    ShortVector position;
    data = (ShotHitData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    data->timer--;
    if (data->timer == 0) {
        self->state = 2;
    }
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    ExplosivePod_DrawSprite(self);
    if (data->timer > 95) {
        if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
            self->state = 2;
        }
    } else {
        if ((data->hit.flags & (HIT_TOUCH | HIT_BODY | HIT_FROM_PLAYER)) != 0) {
            self->state = 2;
        }
    }
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        self->state = 2;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        size = 16;
        hitKind = HIT_CLASS_ENEMY;
    } else {
        size = 20;
        hitKind = 0x600000;
    }
    indexBits = (uint32_t)self->index << 24 | hitKind;
    hitSphere = (size >> 2) | HIT_NO_LOCK_ON;
    AddHitSphere(&position.x, &data->hit, indexBits | hitSphere,
                 (HIT_NO_DAMAGE_FROM_TARGETS | HIT_ATTACK | HIT_KNOCKDOWN | 8));
}

/* 0x800F1C78 */
uint32_t StraightBullet_FlyMissile(SceneObject *self, HitRecord *hit)
{
    uint32_t size;
    uint32_t sphere;
    uint32_t indexBits;
    uint32_t *packet;
    EntityRotation *rotation;
    RecoveredShortVector3 position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    self->previousPosition = self->position.coordinates;
    rotation = &self->rotation;
    SAVE_PREVIOUS_FACING(self);
    if (self->entityCollision != 0 || (hit->flags & HIT_TOUCH) != 0) {
        return 1;
    }
    /* The flight timer is read and decremented as an unsigned halfword. */
    if (--*(uint16_t *)&self->spawn.values.spawnValue != 0) {
        MovePositionByRotation(&self->position.coordinates, rotation, 0, 0, self->velocity.z);
        ORIGINAL_STACK_PAIR(0x1F800348, OriginalObjectAddress(self) + 0x10, ORIGINAL_OBJECT_TABLE_ADDRESS); /* original stack */
        size = (self->variant & 3) * 8 + 32;
        if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, size) != 0) {
            return 3;
        }
        packet = g_nextEffectPacket;
        packet[1] = 0x2c808080;
        packet[2] =
            (uint16_t)self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
        packet[4] = self->position.components.z.parts.units;
        packet[0x11] = 0x7fc0;
        packet[7] = 0x7fc0;
        packet[3] = 0x7cd060c0;
        packet[5] = 0x2f60df;
        packet[0x13] = 0x7fdf;
        packet[9] = 0x7fdf;
        packet[6] =
            ((*(uint16_t *)&self->spawn.values.spawnValue * 256) & 0xfff) << 16 | (self->variant & 3) * 0x10 + 0x18;
        packet[8] = 0;
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
        hit->flags = 0;
        hit->x = self->previousPosition.x.parts.units;
        hit->z = self->previousPosition.z.parts.units;
        g_nextEffectPacket = packet + 10;
        indexBits = (uint32_t)self->index << 24;
        sphere = (size >> 2) | HIT_CLASS_ENEMY_ATTACK;
        AddHitSphere(&position.x, hit, indexBits | sphere, *(uint16_t *)&self->spawn.values.spawnValue2 | HIT_ATTACK);
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 2;
}

/* 0x800FD268 */
void BolaShot_Init(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (!AttachEntityModelDefault(self)) {
        RemoveObject(self);
        return;
    }
    self->maxLife = 255;
    self->life = 255;
    self->collisionShape = &g_bolaShotCollisionShape;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->flags |= ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[7]);
    COPY_FACING(BOLA_SHOT_DATA(self)->savedVelocityXData, self->rotation);
    PlaySoundAt(SOUND_BOLA_SHOT_FIRE, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
}

/* 0x800FDCF0 */
void GalgalfummiBubble_HomeInOnPlayer(SceneObject *self)
{
    EntityPosition target;
    PaddedShortVector point;
    GalgalfummiBubbleData *data;
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - 0x800000;
    target.z.value = g_player.position.components.z.value;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    data = GALGALFUMMI_BUBBLE_DATA(self);
    data->distance = GetDistanceXZ(&target, &self->position.coordinates);
    data->heading = GetHeadingTo(&target, &self->position.coordinates);
    data->pitch = ANGLE_180 - GetPitchTo(&target, &self->position.coordinates);
    if (data->timer < 370) {
        data->flags |= 1;
    } else {
        data->flags &= ~1;
    }
    if ((data->flags & 1) != 0) {
        TurnTowardStoredAngles(self, &target);
    }
    MoveEntityByRotation((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    --data->timer;
    if (data->timer == 0) {
        self->state = 2;
    }
    QueueFadingSpriteAtObject(self);
    if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 48) != 0) {
        self->state = 2;
        return;
    }
    if (data->timer > 370) {
        if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
            self->state = 2;
        }
    } else if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_ARMOR)) != 0) {
        self->state = 2;
    }
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        self->state = 2;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    AddHitSphere(&point.x, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0xc)),
                 (HIT_NO_DAMAGE_FROM_TARGETS | HIT_ATTACK | 8));
}

/* 0x800FD324 */
void BolaShot_SpinThenBounceOff(SceneObject *self)
{
    BolaShotData *data;
    EntityStats *stats;
    uint32_t wallFloorHits;
    uint32_t attack;
    SmallEntity *streak;
    ShortVector point;
    ShortVector previousPoint;

    data = BOLA_SHOT_DATA(self);
    self->airborne = 1;
    if (self->step == 0) {
        MovePositionByRotation(&self->position.coordinates, &data->savedVelocityXData.savedFacing.rotation, 0, 0,
                               -1152);
        self->rotation.heading -= ANGLE_45;
        wallFloorHits = MoveAndReportWallFloorHits(self);
        if ((wallFloorHits & 3) != 0 || (data->hit.flags & HIT_TOUCH) != 0) {
            PlaySoundAt(SOUND_BOLA_SHOT_BOUNCE, &self->position.coordinates);
            self->velocity.y = -640;
            self->step = 1;
            return;
        }
        stats = g_entityStats[0x24];
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        previousPoint.x = self->previousPosition.x.parts.units;
        previousPoint.y = self->previousPosition.y.parts.units;
        previousPoint.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        attack = (self->variant != 0) << 19;
        AddHitCapsule(&point.x, 8, &previousPoint.x, 8, &data->hit, (uint32_t)self->index << 24 | 0x601000,
                      (attack | HIT_ATTACK) | stats->shotDamage);
        streak = CreateSmallEntity();
        if (streak != 0) {
            streak->flags = 3;
            streak->type = 0x10;
            streak->variant = 0;
            streak->spawnFlags |= SPAWN_LATE_UPDATE;
            streak->spawn.settings.spawnSetting = (self->rotation.roll & ANGLE_MASK) >> 6;
            streak->spawn.settings.spawnSetting2 = (-self->rotation.heading & ANGLE_MASK) >> 6;
            streak->spawn.settings.spawnSetting3 = (self->previousRotation.roll & ANGLE_MASK) >> 6;
            streak->spawn.settings.spawnSetting4 = (-self->previousRotation.heading & ANGLE_MASK) >> 6;
            streak->position.x = self->position.components.x.parts.units;
            streak->position.y = self->position.components.y.parts.units;
            streak->position.z = self->position.components.z.parts.units;
            SMALL_EFFECT_DATA(streak)->extra.spinTrail.x = self->previousPosition.x.parts.units;
            SMALL_EFFECT_DATA(streak)->extra.spinTrail.y = self->previousPosition.y.parts.units;
            SMALL_EFFECT_DATA(streak)->extra.spinTrail.z = self->previousPosition.z.parts.units;
            return;
        }
    } else {
        MovePositionAtHeading(&self->position.coordinates, data->savedVelocityXData.savedFacing.rotation.heading, 0,
                              self->velocity.y, 144);
        self->velocity.y += 64;
        self->rotation.heading -= ANGLE_45;
        self->rotation.roll += ANGLE_45;
        wallFloorHits = MoveAndReportWallFloorHits(self);
        if ((wallFloorHits & 2) != 0) {
            RemoveObject(self);
        }
    }
}

/* 0x800F2454 */
void DamagingParticles_RunState(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_damagingParticlesStates[self->state](self);
}

/* 0x800FD1E4 */
void UpdateBolaShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bolaShotStates[self->state](self);
}

/* 0x801012AC */
void BolaShotSpinTrail_Init(SmallEntity *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    self->state = 1;
    self->phase = 0;
    BolaShotSpinTrail_DrawAndFade(self);
}

/* 0x801012D4 */
void BolaShotSpinTrail_DrawAndFade(SmallEntity *self)
{
    PaddedShortVector point;
    PaddedShortVector v1[3];
    PaddedShortVector v2[3];
    uint32_t startScreenPoints[3];
    uint32_t endScreenPoints[3];
    LongVector viewPosition;
    uint32_t colors[2];
    int depth;
    TexturePageAndGouraudQuadBlock *packet;
    uint32_t *ot;
    SmallEffectData *data;
    signed char i;
    short cosine;
    short spinSin;
    int tiltSin;

    data = SMALL_EFFECT_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase++;
            data->extra.spinTrail.fade = 7;
        case 1:
            MakeFadeLevelColorPair(colors, data->extra.spinTrail.fade);
            if (--data->extra.spinTrail.fade == 0)
                self->phase++;
            break;
        case 2:
            RemoveSmallEntity(self);
            return;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    packet = (TexturePageAndGouraudQuadBlock *)g_nextPacket;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting];
    spinSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting];
    v1[0].x = 0;
    v1[0].y = 0;
    v1[1].x = -(cosine * 64) >> 12;
    v1[1].y = -(spinSin * 64) >> 12;
    v1[2].x = cosine * 64 >> 12;
    v1[2].y = spinSin * 64 >> 12;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting2];
    tiltSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting2];
    v1[0].z = v1[0].x * tiltSin >> 12;
    v1[0].x = v1[0].x * cosine >> 12;
    v1[1].z = v1[1].x * tiltSin >> 12;
    v1[1].x = v1[1].x * cosine >> 12;
    v1[2].z = v1[2].x * tiltSin >> 12;
    v1[2].x = v1[2].x * cosine >> 12;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting3];
    spinSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting3];
    v2[0].x = 0;
    v2[0].y = 0;
    v2[1].x = -(cosine * 64) >> 12;
    v2[1].y = -(spinSin * 64) >> 12;
    v2[2].x = cosine * 64 >> 12;
    v2[2].y = spinSin * 64 >> 12;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting4];
    tiltSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting4];
    v2[0].z = v2[0].x * tiltSin >> 12;
    v2[0].x = v2[0].x * cosine >> 12;
    v2[1].z = v2[1].x * tiltSin >> 12;
    v2[1].x = v2[1].x * cosine >> 12;
    v2[2].z = v2[2].x * tiltSin >> 12;
    v2[2].x = v2[2].x * cosine >> 12;
    i = 2;
    point.x = self->position.x + v1[i].x;
    point.y = self->position.y + v1[i].y;
    point.z = self->position.z + v1[i].z;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4))
        return;
    if (viewPosition.z < 48)
        return;
    gte_rtps();
    gte_stsxy(&startScreenPoints[2]);
    point.x = data->extra.spinTrail.x + v2[i].x;
    point.y = data->extra.spinTrail.y + v2[i].y;
    point.z = data->extra.spinTrail.z + v2[i].z;
    gte_ldv0(&point);
    gte_rtps();
    gte_stsxy(&endScreenPoints[2]);
    do {
        i--;
        point.x = self->position.x + v1[i].x;
        point.y = self->position.y + v1[i].y;
        point.z = self->position.z + v1[i].z;
        gte_ldv0(&point);
        gte_rtps();
        gte_stsxy(&startScreenPoints[i]);
        point.x = data->extra.spinTrail.x + v2[i].x;
        point.y = data->extra.spinTrail.y + v2[i].y;
        point.z = data->extra.spinTrail.z + v2[i].z;
        gte_ldv0(&point);
        gte_rtps();
        gte_stsxy(&endScreenPoints[i]);
    } while (i != 0);
    gte_avsz4();
    gte_stszotz(&depth);
    ot = &g_orderingTable[depth];
    packet->page.code[0] = 0xe1000220;
    *(uint32_t *)&packet->page = PACKET_TAG(&packet->gouraudQuad, 1);
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = 0x3a000000;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &startScreenPoints[1]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[0];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &startScreenPoints[0]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = 0;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &endScreenPoints[1]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[1];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &endScreenPoints[0]); /* frame interpolation */
    packet->gouraudQuad.tag = *ot | 0x8000000;
    *ot = PACKET_ADDRESS(packet);
    packet++;
    packet->page.code[0] = 0xe1000220;
    *(uint32_t *)&packet->page = PACKET_TAG(&packet->gouraudQuad, 1);
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = 0x3a000000;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &startScreenPoints[2]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[0];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &startScreenPoints[0]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = 0;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &endScreenPoints[2]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[1];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &endScreenPoints[0]); /* frame interpolation */
    packet->gouraudQuad.tag = *ot | 0x8000000;
    *ot = PACKET_ADDRESS(packet);
    packet++;
    g_nextPacket = (uint32_t *)packet;
}

/* 0x80101270 */
void UpdateBolaShotSpinTrail(SmallEntity *self)
{
    g_bolaShotSpinTrailStates[self->state](self);
}

/* 0x800FDC54 */
void GalgalfummiBubble_Init(SceneObject *self)
{
    int distanceXZ;
    EntityPosition target;
    GalgalfummiBubbleData *data = GALGALFUMMI_BUBBLE_DATA(self);
    CollisionShape **collisionShape = &self->collisionShape;

    target.x.value = g_playerEntity.position.components.x.value;
    target.y.value = g_playerEntity.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_playerEntity.position.components.z.value;
    distanceXZ = GetDistanceXZ(&target, &self->position.coordinates);
    data->distance = distanceXZ;
    data->hit.flags = 0;
    data->timer = 400;
    data->frame = 0;
    data->speed = self->velocity.z;
    data->spin = 0;
    *collisionShape = &g_galgalfummiBubbleCollisionShape;
    QueueFadingSpriteAtObject(self);
    self->state = 1;
}

/* 0x800F6584 */
void QueueSpriteAtObject(SceneObject *self)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = 0xf0008080;
    packet[3] = 0x22000000;
    packet[2] =
        (uint16_t)self->position.components.x.parts.units | ((uint32_t)self->position.components.y.parts.units << 16);
    packet[4] = (uint16_t)self->position.components.z.parts.units | 0x20000;
    packet[5] = (uint32_t)(((self->variant & 3) << 5) + 0x30) << 16;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x800FDFE0 */
void QueueFadingSpriteAtObject(SceneObject *self)
{
    GalgalfummiBubbleData *data = GALGALFUMMI_BUBBLE_DATA(self);
    int distance = data->distance;
    unsigned shade;
    ShortVector position;
    uint32_t *packet;
    if (distance < 1536)
        shade = 128;
    else if (distance < 3584)
        shade = 128 - ((distance - 1536) >> 4);
    else
        shade = 0;
    packet = g_nextEffectPacket;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    packet[1] = shade | 0x2e000000 | shade << 8 | shade << 16;
    packet[2] = (unsigned)(uint16_t)position.x | ((unsigned)(uint16_t)position.y << 16);
    packet[3] = (unsigned)data->spin | 0x7dd3c000;
    packet[4] = (uint16_t)position.z;
    packet[5] = (data->spin + 0x1f) | 0x2ec000;
    packet[6] = 0x30;
    packet[7] = (unsigned)data->spin | 0xdf00;
    packet[8] = 0;
    packet[9] = (data->spin + 0x1f) | 0xdf00;
    packet += 10;
    g_nextEffectPacket = packet;
}

/* The target is not used. */
/* 0x800FDF84 */
void TurnTowardStoredAngles(SceneObject *self, EntityPosition *target)
{
    GalgalfummiBubbleData *data = GALGALFUMMI_BUBBLE_DATA(self);
    int16_t angle;
    TurnEntityTowardNoSnap((EntityBody *)self, data->heading, 16);
    angle = self->rotation.pitch;
    if (data->pitch - (int)angle > 0) {
        self->rotation.pitch = angle + 16;
        return;
    }
    self->rotation.pitch = angle - 16;
}
