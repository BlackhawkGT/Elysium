#include "angles.h"
#include "attached_flame_work.h"
#include "audio_listener.h"
#include "boss_functions.h"
#include "boss_master_tables2.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "harin_chase.h"
#include "hit_record.h"
#include "klaymoor.h"
#include "klaymoor_projectile_state_calls.h"
#include "klaymoor_projectile_tables.h"
#include "klaymoor_ring_points.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

int16_t g_klaymoorProjectileLaunchPoints[28] = {
    -68, -40, 0, 3, -68, -40, 0, 3, 68, -40, 0, 6, 68, -40, 0, 6, 0, 14, -58, 8, 33, 36, 0, 5, 0, 133, 0, 7,
};

/* 0x800F3A8C */
void KlaymoorProjectile_QueueSpinningQuad(SceneObject *self)
{
    uint32_t *packet;
    int spin;
    self->rotation.roll += 256;
    spin = self->rotation.roll;
    packet = (uint32_t *)g_nextEffectPacket;
    packet[1] = 0x2e808080;
    packet[2] = *(uint16_t *)&self->position.components.x.parts.units |
                ((uint32_t)self->position.components.y.parts.units << 16);
    packet[4] = self->position.components.z.parts.units;
    packet[3] = 0x3cf8a0c0;
    packet[5] = 0x2ea0df;
    packet[7] = 0xbfc0;
    packet[9] = 0xbfdf;
    packet[6] = (spin << 16) | 0x2d;
    packet[8] = 0;
    packet += 10;
    packet[1] = 0xf0101000;
    packet[3] = 0x2240c020;
    packet[2] = ((uint32_t)self->position.components.y.parts.units << 16) |
                *(uint16_t *)&self->position.components.x.parts.units;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x10000;
    packet[5] = 0x28;
    packet[0] = 0x4000;
    packet += 6;
    (*(uintptr_t *)&g_nextEffectPacket) = (uintptr_t)packet;
}

/* 0x800F3050 */
void KlaymoorProjectile_SlowToStop(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase = 1;
            self->velocity.y = 0;
            self->velocity.z = -320;
            self->acceleration.y = 2;
            self->acceleration.z = 20;
            data->timer = 16;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                self->phase++;
            }
            break;
        case 2:
            self->velocity.z += self->acceleration.z;
            if (0 <= self->velocity.z) {
                ENTITY_RESET_PHASE(self);
                self->velocity.z = 0;
                self->step++;
            }
            KlaymoorProjectile_BobUpAndDown((struct SceneObject *)self);
            break;
    }
    uint32_t moveFromZ = (uint32_t)self->position.components.z.value; /* original stack */
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    WriteOriginalStackAfterObjectMove(self, &self->position, moveFromZ); /* original stack */
}

/* Each launcher has x, y, z, and a model part in the shared table. */
/* 0x800F2C2C */
void KlaymoorProjectile_LaunchFromParent(SceneObject *self)
{
    Actor *parent;
    int i;
    int pointStride;
    const short *launchPoints;
    struct {
        short localPoint[4];
        short point[4];
    } points;
    parent = KLAYMOOR_PROJECTILE_DATA(self)->parent;
    if (*(signed char *)&parent->animationPose == 0x19) {
        if (parent->animation != 0xd) {
            return;
        }
        self->velocity.y = 384;
        self->acceleration.y = 24;
        self->step++;
        PlaySoundAt(SOUND_KLAYMOOR_PROJECTILE_LAUNCH, &self->position.coordinates);
    }
    if (parent->animation == 0xd) {
        launchPoints = g_klaymoorProjectileLaunchPoints;
        pointStride = 4;
        i = (signed char)self->spawn.settings.spawnSetting * pointStride;
        points.localPoint[0] = launchPoints[i++];
        points.localPoint[1] = launchPoints[i++];
        points.localPoint[2] = launchPoints[i++];
        TransformPointByModelPart(parent, launchPoints[i], points.localPoint, points.point);
        self->position.components.x.parts.units = points.point[0];
        self->position.components.y.parts.units = points.point[1] - 32;
        self->position.components.z.parts.units = points.point[2];
    }
}

/* 0x800F3624 */
void KlaymoorProjectile_BobUpAndDown(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    int speed;
    switch (data->mode) {
        case 0:
            ++data->mode;
            data->bobHeight = self->position.components.y.parts.units - (rand() & 255) - 32;
        case 1:
            speed = self->velocity.y;
            speed -= self->acceleration.y;
            if (speed < -64)
                speed = -64;
            self->velocity.y = (uint16_t)speed;
            self->position.components.y.parts.units += speed >> 4;
            if (self->position.components.y.parts.units <= data->bobHeight)
                ++data->mode;
            return;
        case 2:
            speed = self->velocity.y;
            speed += self->acceleration.y;
            if (speed > 64)
                speed = 64;
            self->velocity.y = (uint16_t)speed;
            self->position.components.y.parts.units += speed >> 4;
            if (self->position.components.y.parts.units >= data->bobHeight)
                data->mode = 1;
    }
}

/* 0x800F2018 */
void UpdateKlaymoorProjectile(SceneObject *callbackSelf)
{
    SceneObject *self = callbackSelf;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_klaymoorProjectileStates[self->state](self);
}

/* 0x800F2378 */
void KlaymoorProjectile_RunVariant(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    g_klaymoorProjectileVariants[self->variant](self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
}

/* 0x800F38A8 */
void KlaymoorProjectile_Expire(SceneObject *self)
{
    Model *explosion;
    int count;
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    KlaymoorWaveData *trail = KLAYMOOR_WAVE_DATA(self);
    switch (self->variant) {
        case 2:
            if (self->step == 0) {
                self->step++;
                data->timer = 15;
            }
            data->timer--;
            if (data->timer == 0) {
                self->state++;
            }
            for (count = 4; count > 0; count--) {
                trail->points[count].x = trail->points[count - 1].x;
                trail->points[count].y = trail->points[count - 1].y;
                trail->points[count].z = trail->points[count - 1].z;
            }
            for (count = 9; count > 5; count--) {
                trail->points[count].x = trail->points[count - 1].x;
                trail->points[count].y = trail->points[count - 1].y;
                trail->points[count].z = trail->points[count - 1].z;
            }
            DrawKlaymoorProjectileGrid(self, (struct EntityMatrix *)trail);
            break;
        case 4:
            self->state++;
            KLAYMOOR_DATA(data->parent)->roundCount--;
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->spawnFlags |= 2;
                explosion->type = 7;
                explosion->variant = 0;
                *(WorldPoint *)&explosion->position = *(WorldPoint *)&self->position;
                explosion->spawn.values.spawnValue = 50;
                explosion->spawn.values.spawnValue2 = 8;
                return;
            }
            break;
        default:
            self->state++;
    }
}

/* 0x800F2514 */
void KlaymoorProjectile_DriftRandomly(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    if (!self->phase) {
        self->phase++;
        self->velocity.y = 0;
        data->timer = (rand() & 31) + 3;
    }
    --data->timer;
    if (!data->timer) {
        self->phase = 0;
        ++self->step;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -400);
}

/* 0x800F2670 */
void KlaymoorProjectile_CountDownAndDrift(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    --data->timer;
    if (data->timer == 0)
        ++self->state;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -400);
}

/* 0x800F3818 */
void KlaymoorProjectile_MoveWithTrail(SceneObject *self)
{
    KlaymoorWaveData *trail = KLAYMOOR_WAVE_DATA(self);
    int count;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -800);
    /* This trail keeps only x and z in each point's first two halfwords. */
    for (count = 7; count > 0; count--) {
        trail->points[count].x = trail->points[count - 1].x;
        trail->points[count].y = trail->points[count - 1].y;
    }
    trail->points[0].x = self->position.components.x.parts.units;
    trail->points[0].y = self->position.components.z.parts.units;
}

/* 0x800F3E80 */
void KlaymoorProjectile_DrawTrailPoints(SceneObject *self)
{
    SpritePacket *packet = (SpritePacket *)g_nextEffectPacket;
    KlaymoorWaveData *trail = (KlaymoorWaveData *)&self->matrix;
    int count;
    for (count = 0; count < 8; count++) {
        packet->code = 0xf0101000;
        packet->clut = 0x2240c020;
        packet->xy0 = ((uint32_t)self->position.components.y.parts.units << 16) | (uint16_t)trail->points[count].x;
        packet->xy1 = (uint16_t)trail->points[count].y | 0x10000;
        packet->wh = 50;
        packet->tag = 0x4000;
        packet++;
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F3D54 */
void KlaymoorProjectile_DrawLineSegments(SceneObject *self, KlaymoorWaveData *record)
{
    uint32_t *packet = g_nextEffectPacket;
    int count = 0;
    int steps;
    int x, y, z, dx, dy, dz;
    do {
        x = record->points[count].x << 16;
        y = record->points[count].y << 16;
        z = record->points[count].z << 16;
        dx = ((record->points[count + 1].x << 16) - x) >> 2;
        dy = ((record->points[count + 1].y << 16) - y) >> 2;
        dz = ((record->points[count + 1].z << 16) - z) >> 2;
        steps = 4;
        do {
            packet[1] = 0xf0100010;
            packet[3] = 0x22f080f0;
            packet[2] = y & 0xffff0000 | (x >> 16) & 0xffff;
            packet[4] = (z >> 16) & 0xffff | 0x30000;
            packet[5] = 0xc;
            packet[0] = 0x4000;
            packet += 6;
            x += dx;
            y += dy;
            z += dz;
        } while (--steps != 0);
    } while (++count < 8);
    g_nextEffectPacket = packet;
}

/* 0x800F27B4 */
void KlaymoorProjectile_SwimInWave(SceneObject *self)
{
    KlaymoorWaveData *trail = KLAYMOOR_WAVE_DATA(self);
    ShortVector displacement;
    short sway;
    int i;
    unsigned phase;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    const short *cosTable;
    const short *sinTable;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -800);
    cosTable = rcossin_tbl + 1;
    sinTable = cosTable - 1;
    trail->phase += 512;
    phase = trail->phase;
    sway = cosTable[(phase & ANGLE_MASK) * 2] * 30 >> 12;
    displacement.x = sway;
    displacement.y = sinTable[(phase & ANGLE_MASK) * 2] * -30 >> 12;
    displacement.z = -(sinTable[(self->rotation.heading & ANGLE_MASK) * 2] * sway) >> 12;
    displacement.x = cosTable[(self->rotation.heading & ANGLE_MASK) * 2] * sway >> 12;
    for (i = 4; i > 0; i--) {
        trail->points[i].x = trail->points[i - 1].x;
        trail->points[i].y = trail->points[i - 1].y;
        trail->points[i].z = trail->points[i - 1].z;
    }
    for (i = 9; i > 5; i--) {
        trail->points[i].x = trail->points[i - 1].x;
        trail->points[i].y = trail->points[i - 1].y;
        trail->points[i].z = trail->points[i - 1].z;
    }
    trail->points[0].x = self->position.components.x.parts.units + displacement.x;
    trail->points[0].y = self->position.components.y.parts.units + displacement.y;
    trail->points[0].z = self->position.components.z.parts.units + displacement.z;
    trail->points[5].x = self->position.components.x.parts.units - displacement.x;
    trail->points[5].y = self->position.components.y.parts.units - displacement.y;
    trail->points[5].z = self->position.components.z.parts.units - displacement.z;
}

/* 0x800F3758 */
void KlaymoorProjectile_RunTrailStep(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ShortVector position;
    /* This unused path runs the trail's steps, which sit partway into the shared step table. */
    SceneObjectFunc *trailSteps = g_klaymoorProjectileHitSphereSteps + 3;
    trailSteps[self->step](self);
    if (TestEntityMapCollision(self) < 0) {
        if ((MoveEntityWithMapCollision((struct EntityBody *)self) &
             (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            ENTITY_START_STATE(self, 2);
            return;
        }
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x400004),
                 HIT_NO_DANGER_WARNING | HIT_ATTACK | 0xf);
    KlaymoorProjectile_DrawTrailPoints(self);
}

/* 0x800F25A4 */
void KlaymoorProjectile_TrackPlayer(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    int climb;
    int targetHeight;
    uint32_t heading;
    Player *player;
    if (self->phase == 0) {
        self->phase++;
        self->velocity.y = 0;
        data->timer = 150;
    }
    data->timer--;
    if (data->timer == 0) {
        self->step++;
        data->timer = 30;
    }
    player = &g_player;
    targetHeight = self->position.components.y.parts.units + 100;
    climb = player->position.components.y.parts.units - targetHeight;
    climb >>= 2;
    heading = (uint32_t)GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, climb, -400);
}

/* 0x800F2F80 */
void KlaymoorProjectile_RunStepWithHitSphere(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    uint32_t mapHits;
    ShortVector position;
    g_klaymoorProjectileHitSphereSteps[self->step](self);
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if ((data->hit.flags & 0xff0000) == 0) {
        AddHitSphere(&position.x, &data->hit,
                     (uint32_t)self->index << 24 | (HIT_COMPARE_STRENGTH | HIT_NO_LOCK_ON | 0x400005), HIT_BODY);
        WriteOriginalStackLoopRegisters(0x1F800348); /* original stack */
        if (0 <= TestEntityMapCollision(self)) {
            return;
        }
        mapHits = MoveEntityWithMapCollision((struct EntityBody *)self);
        WriteOriginalStackAfterMapCollision(0x1F800348, OriginalObjectAddress(self)); /* original stack */
        if ((mapHits & 0x3f00) == 0) {
            return;
        }
    }
    ENTITY_START_STATE(self, 2);
}

/* 0x800F26C4 */
void KlaymoorProjectile_UpdateChild(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Actor *parent;
    const EntityStats *stats;
    ShortVector previousPosition;
    EntityMatrix *grid = &self->matrix;

    parent = KLAYMOOR_PROJECTILE_DATA(self)->parent;
    g_klaymoorProjectileChildSteps[self->step](self);
    previousPosition.x = self->previousPosition.x.parts.units;
    previousPosition.y = self->previousPosition.y.parts.units;
    previousPosition.z = self->previousPosition.z.parts.units;
    stats = g_entityStats[parent->type] + parent->variant;
    AddHitSphere(&previousPosition.x, &KLAYMOOR_PROJECTILE_DATA(self)->hit,
                 (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                 stats->typeValues.klaymoor.knockdownShotDamage | (HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_KNOCKDOWN));
    WriteOriginalStackLoopRegisters(0x1F800348); /* original stack */
    if (TestEntityMapCollision(self) < 0) {
        WriteOriginalStackAfterMapCollision(0x1F800348, OriginalObjectAddress(self)); /* original stack */
        if ((MoveEntityWithMapCollision((struct EntityBody *)self) &
             (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
    ORIGINAL_STACK(0x1F800350) = OriginalActorAddress(KLAYMOOR_PROJECTILE_DATA(self)->parent); /* original stack */
    DrawKlaymoorProjectileGrid(self, grid);
}

/* 0x800F23E8 */
void KlaymoorProjectile_RunStepWithElectricHitSphere(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int soundTimer;
    Actor *parent;
    const EntityStats *stats;
    ShortVector position;
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);

    soundTimer = self->spawn.settings.spawnSetting2 - 1;
    parent = data->parent;
    self->spawn.settings.spawnSetting2 = soundTimer;
    if ((signed char)soundTimer == -1) {
        self->spawn.settings.spawnSetting2 = 5;
        PlaySoundAt(SOUND_KLAYMOOR_ELECTRIC_SHOT_BUZZ, &self->position.coordinates);
    }
    g_klaymoorProjectileSteps[self->step](self);
    WriteOriginalStackLoopRegisters(0x1F800348); /* original stack */
    if (TestEntityMapCollision(self) < 0) {
        WriteOriginalStackAfterMapCollision(0x1F800348, OriginalObjectAddress(self)); /* original stack */
        if ((MoveEntityWithMapCollision((struct EntityBody *)self) &
             (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            ENTITY_START_STATE(self, 2);
            return;
        }
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    stats = g_entityStats[parent->type] + parent->variant;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400007),
                 stats->typeValues.klaymoor.electricShotDamage | (HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_ELECTRIC));
    KlaymoorProjectile_QueueSpinningQuad(self);
}

/* 0x800F3150 */
void KlaymoorProjectile_DriftUntilPlayerNear(SceneObject *self)
{
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);
    /* heading first holds the random travel distance. */
    int heading;
    int distance;
    int speed;
    ResidualVector step;
    EntityPosition goal;

    READ_ORIGINAL_STACK_FRACTIONS(goal, 0x1F800348); /* original stack */
    switch (self->phase) {
        case 0:
            self->phase++;
            heading = (rand() & 0x3ff) + 768;
            goal = self->position.coordinates;
            MovePositionAtHeading(&goal, self->rotation.heading, 0, 0, -(heading * 16));
            data->goalX = goal.x.parts.units;
            data->goalZ = goal.z.parts.units;
        case 1:
            goal.x.parts.units = data->goalX;
            goal.y.parts.units = 0;
            goal.z.parts.units = data->goalZ;
            ORIGINAL_STACK_PAIR(0x1F800348, (uint32_t)goal.x.value, (uint32_t)goal.z.value); /* original stack */
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            distance = GetDistanceXZ(&self->position.coordinates, &goal);
            speed = distance >> 5;
            if (speed > 96) {
                speed = 96;
            }
            if (speed < 16) {
                speed = 16;
            }
            step = MakeHeadingVectorXZ((short)heading, -speed);
            MoveEntityLocal((struct EntityBody *)self, step.x, 0, step.z);
            if (distance < 50) {
                self->phase++;
            }
            break;
    }
    if (GetDistanceXZ(&self->position.coordinates, &g_playerEntity.position.coordinates) <= 1280) {
        RaiseAreaSignal(data->signal, 1);
        if (ReadAreaSignal(data->waitSignal, 2) != 0) {
            ENTITY_RESET_PHASE(self);
            self->step++;
        }
    }
    KlaymoorProjectile_BobUpAndDown(self);
}

/* 0x800F3B60 */
void DrawKlaymoorProjectileGrid(const void *unused, EntityMatrix *grid)
{
    EffectPacket *packet;
    int i;
    int j;
    int x;
    int y;
    int z;
    int dx;
    int dy;
    int dz;

    /* Points 0-4 and 5-9 are the two sides of the trail. */
    packet = (EffectPacket *)g_nextEffectPacket;
    for (i = 0; i < 4; i++) {
        x = ((KlaymoorWaveData *)grid)->points[i].x << 16;
        y = ((KlaymoorWaveData *)grid)->points[i].y << 16;
        z = ((KlaymoorWaveData *)grid)->points[i].z << 16;
        dx = ((((KlaymoorWaveData *)grid)->points[i + 1].x << 16) - x) >> 2;
        dy = ((((KlaymoorWaveData *)grid)->points[i + 1].y << 16) - y) >> 2;
        dz = ((((KlaymoorWaveData *)grid)->points[i + 1].z << 16) - z) >> 2;
        for (j = 4; j != 0; j--) {
            packet->c = 0xf0000000;
            packet->mode = 0x22f080f0;
            packet->xy = (y & 0xffff0000) | ((x >> 16) & 0xffff);
            packet->z = ((z >> 16) & 0xffff) | 0x20000;
            packet->tex = 0x16;
            packet->tag = 0x4000;
            packet++;
            x += dx;
            y += dy;
            z += dz;
        }
        x = ((KlaymoorWaveData *)grid)->points[i + 5].x << 16;
        y = ((KlaymoorWaveData *)grid)->points[i + 5].y << 16;
        z = ((KlaymoorWaveData *)grid)->points[i + 5].z << 16;
        dx = ((((KlaymoorWaveData *)grid)->points[i + 6].x << 16) - x) >> 2;
        dy = ((((KlaymoorWaveData *)grid)->points[i + 6].y << 16) - y) >> 2;
        dz = ((((KlaymoorWaveData *)grid)->points[i + 6].z << 16) - z) >> 2;
        for (j = 4; j != 0; j--) {
            packet->c = 0xf0000000;
            packet->mode = 0x2280f080;
            packet->xy = (y & 0xffff0000) | ((x >> 16) & 0xffff);
            packet->z = ((z >> 16) & 0xffff) | 0x20000;
            packet->tex = 0x16;
            packet->tag = 0x4000;
            packet++;
            x += dx;
            y += dy;
            z += dz;
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F29BC */
void KlaymoorProjectile_RunStepWithSegmentHitSpheres(SceneObject *self)
{
    /* i and radius also hold the roll and its target. */
    int i;
    int radius;
    uint32_t angle;
    KlaymoorWaveData *ring;
    LongVector offset;
    short center[4];
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);

    ring = KLAYMOOR_WAVE_DATA(self);
    g_klaymoorProjectileRunStepWithSegmentHitSpheresHandlers[self->step](self);
    for (i = 0; i < 8; i++) {
        center[0] = ring->points[i].x;
        center[1] = ring->points[i].y;
        center[2] = ring->points[i].z;
        AddHitSphere(center, &data->hit, (self->index << 24) | (HIT_NO_LOCK_ON | 0x400004),
                     HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_KNOCKDOWN | 0x1b);
        i++;
    }
    if (TestEntityMapCollision(self) < 0 && (MoveEntityWithMapCollision((struct EntityBody *)self) &
                                             (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        ENTITY_START_STATE(self, 2);
    }
    i = self->rotation.roll;
    radius = (self->previousRotation.heading - self->rotation.heading) * 8;
    if (i < radius) {
        if (radius - i < 32) {
            i = radius;
        } else {
            i += 32;
        }
        self->rotation.roll = i;
    } else {
        if (i > radius) {
            if (i - radius < 32) {
                i = radius;
            } else {
                i -= 32;
            }
        }
        self->rotation.roll = i;
    }
    i = data->mode;
    radius = data->radius;
    if (i != radius) {
        if (i > radius) {
            radius++;
        } else {
            radius--;
        }
        data->radius = radius;
    }
    angle = (uint16_t)(ring->phase += 128);
    for (i = 0; i < 8; i++) {
        offset = RotateVectorYXZ(&self->rotation, rcossin_tbl[(angle & ANGLE_MASK) * 2] * radius >> 8, 0,
                                 -(*(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) * radius) >> 8);
        angle += ANGLE_45;
        ring->points[i].x = (offset.x + self->position.components.x.value) >> 16;
        ring->points[i].y = (offset.y + self->position.components.y.value) >> 16;
        ring->points[i].z = (offset.z + self->position.components.z.value) >> 16;
    }
    ring->points[8].x = ring->points[0].x;
    ring->points[8].y = ring->points[0].y;
    ring->points[8].z = ring->points[0].z;
    ORIGINAL_STACK(0x1F800348) = angle; /* original stack */
    KlaymoorProjectile_DrawLineSegments(self, ring);
}

/* 0x800F2D3C */
void KlaymoorProjectile_SlowAndTurn(SceneObject *self)
{
    int d;
    int heading;
    int turnLevel;
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    KlaymoorProjectileData *data = KLAYMOOR_PROJECTILE_DATA(self);

    d = self->velocity.y - self->acceleration.y;
    if (d < 0) {
        d = 0;
    }
    self->velocity.y = d;
    switch (self->phase) {
        case 0:
            self->phase++;
            data->timer = 10;
        case 1:
            if (--data->timer == 0) {
                self->subPhase = 240;
                self->phase++;
                data->turnLevel = 0;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, -800);
            break;
        case 2:
            if (--self->subPhase != 0) {
                if (data->timer-- == 0) {
                    data->timer = 6;
                    turnLevel =
                        ShortestAngleDelta12(self->rotation.heading,
                                             GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
                    if (turnLevel < 0) {
                        turnLevel = -turnLevel;
                    }
                    turnLevel >>= 8;
                    d = data->turnLevel;
                    if (d > turnLevel) {
                        d--;
                    } else if (d < turnLevel) {
                        d++;
                    }
                    data->turnLevel = d;
                    if (data->turnLevel == 0) {
                        self->subPhase = 0;
                        self->phase++;
                        data->timer = 60;
                        data->mode = 0x32;
                    }
                }
            } else {
                self->subPhase = 0;
                self->phase++;
                data->timer = 60;
                data->mode = 0x32;
            }
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            turnLevel = data->turnLevel;
            TurnEntityToward((struct EntityBody *)self, heading, g_klaymoorProjectileTurnRates[turnLevel]);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, g_klaymoorProjectileSpeeds[turnLevel]);
            break;
        case 3:
            if (--data->timer == 0) {
                ENTITY_START_STATE(self, 2);
                data->turnLevel = 0;
            }
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 24);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, -800);
            break;
    }
}

/* 0x800F62E4 */
void DropToPlayerHeightAndChase(SceneObject *object)
{
    int collision;
    uint32_t mapHit;
    uint32_t heading;
    ShortVector center;
    ChaseShotData *data = CHASE_SHOT_DATA(object);
    switch (object->step) {
        case 0:
            object->step++;
            object->rotation.heading = (short)((rand() & 0xff) << 4);
            object->velocity.y = 64;
            data->targetHeight = ((short *)&g_playerPosY)[1] - 100;
            data->lifetime = 240;
            data->chaseDelay = 60;
            data->clut = 0x7dd1;
            break;
        case 1:
            object->position.components.y.value += object->velocity.y * 4096;
            if (object->position.components.y.parts.units >= data->targetHeight) {
                object->step++;
                object->position.components.y.parts.units = *(volatile uint16_t *)&data->targetHeight;
                object->turnSpeed = 32;
                object->turnAcceleration = 0;
                data->bobAmplitude = 40;
            }
            break;
        case 2:
            object->position.components.y.parts.units =
                (short)(data->bobAmplitude * rcossin_tbl[(object->turnAcceleration & 0xFFF) * 2] >> 12) +
                data->targetHeight;
            object->turnAcceleration += object->turnSpeed;
            break;
    }
    if (data->chaseDelay == 0) {
        heading = GetHeadingTo(&g_player.position.coordinates, &object->position.coordinates);
        TurnEntityToward((struct EntityBody *)object, heading, 128);
    } else {
        data->chaseDelay--;
    }
    MoveEntityLocal((struct EntityBody *)object, 0, 0, -240);
    data->lifetime--;
    if (data->lifetime == 0) {
        ENTITY_START_STATE(object, 2);
    }
    collision = TestEntityMapCollision((EntityBody *)object);
    if (collision < 0) {
        mapHit = MoveEntityWithMapCollision((struct EntityBody *)object);
        if (mapHit & 0x3F00) {
            ENTITY_START_STATE(object, 2);
        }
    }
    if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        ENTITY_START_STATE(object, 2);
    } else {
        center.x = object->position.components.x.parts.units;
        center.y = object->position.components.y.parts.units;
        center.z = object->position.components.z.parts.units;
        AddHitSphere(&center.x, &data->hit, (uint32_t)object->index << 24 | (HIT_NO_LOCK_ON | 0x40000c),
                     g_entityStats[0x7f]->reputationCost | (HIT_ATTACK | HIT_KNOCKDOWN | HIT_ELECTRIC));
    }
    QueueTexturedQuadAtObject(object);
}

/* 0x800F6544 */
void RiseToPlayerHeightAndChase(SceneObject *object)
{
    int collision;
    uint32_t mapHit;
    uint32_t heading;
    ShortVector center;
    ChaseShotData *data = CHASE_SHOT_DATA(object);
    switch (object->step) {
        case 0:
            object->step++;
            object->rotation.heading = (short)((rand() & 0xff) << 4);
            object->velocity.y = -64;
            object->acceleration.y = 2;
            data->targetHeight = ((short *)&g_playerPosY)[1] - 100;
            data->lifetime = 240;
            data->chaseDelay = 60;
            data->clut = 0x3c38;
            break;
        case 1:
            object->position.components.y.value += object->velocity.y * 4096;
            object->velocity.y += object->acceleration.y;
            if (object->velocity.y > 0 && object->position.components.y.parts.units >= data->targetHeight) {
                object->step++;
                object->position.components.y.parts.units = *(volatile uint16_t *)&data->targetHeight;
                object->turnSpeed = 32;
                object->turnAcceleration = 0;
                data->bobAmplitude = 40;
            }
            if (object->velocity.y > 64) {
                object->velocity.y = 64;
            }
            break;
        case 2:
            object->position.components.y.parts.units =
                (short)(data->bobAmplitude * rcossin_tbl[(object->turnAcceleration & 0xFFF) * 2] >> 12) +
                data->targetHeight;
            object->turnAcceleration += object->turnSpeed;
            break;
    }
    if (data->chaseDelay == 0) {
        heading = GetHeadingTo(&g_player.position.coordinates, &object->position.coordinates);
        TurnEntityToward((struct EntityBody *)object, heading, 128);
    } else {
        data->chaseDelay--;
    }
    MoveEntityLocal((struct EntityBody *)object, 0, 0, -240);
    data->lifetime--;
    if (data->lifetime == 0) {
        ENTITY_START_STATE(object, 2);
    }
    collision = TestEntityMapCollision((EntityBody *)object);
    if (collision < 0) {
        mapHit = MoveEntityWithMapCollision((struct EntityBody *)object);
        if (mapHit & 0x3F00) {
            ENTITY_START_STATE(object, 2);
        }
    }
    if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        ENTITY_START_STATE(object, 2);
    } else {
        center.x = object->position.components.x.parts.units;
        center.y = object->position.components.y.parts.units;
        center.z = object->position.components.z.parts.units;
        AddHitSphere(&center.x, &data->hit, (uint32_t)object->index << 24 | (HIT_NO_LOCK_ON | 0x40000c),
                     g_entityStats[0x7f]->reputationCost | (HIT_ATTACK | HIT_KNOCKDOWN | HIT_FIRE));
    }
    QueueTexturedQuadAtObject(object);
}

/* 0x800F3310 */
void KlaymoorProjectile_FlyWithAcceleration(SceneObject *self)
{
    PaddedShortVector target;
    int frames;
    KlaymoorProjectileData *data = (KlaymoorProjectileData *)&self->data;
    switch (self->phase) {
        case 0:
            self->phase++;
            data->timer = (rand() & 7) + 2;
            break;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                self->velocity.x = 0;
                self->phase++;
                self->velocity.z = 0;
                target.x = g_playerEntity.position.components.x.parts.units + (short)((rand() & 0xff) - 128);
                target.y = g_playerEntity.position.components.y.parts.units - 100;
                target.z = g_playerEntity.position.components.z.parts.units + (short)((rand() & 0xff) - 128);
                frames = (rand() & 7) + 10;
                data->timer = (rand() & 3) + 12;
                self->acceleration.x = (target.x - self->position.components.x.parts.units) * 32 / frames / frames;
                self->acceleration.y =
                    ((target.y - self->position.components.y.parts.units) * 32 / frames - self->velocity.y) / frames;
                self->acceleration.z = (target.z - self->position.components.z.parts.units) * 32 / frames / frames;
            }
            break;
        case 2:
            data->timer--;
            if (data->timer == 0) {
                ENTITY_START_STATE(self, 2);
            }
            self->velocity.x += self->acceleration.x;
            self->velocity.y += self->acceleration.y;
            self->velocity.z += self->acceleration.z;
            self->position.components.x.value += self->velocity.x * 4096;
            self->position.components.y.value += self->velocity.y * 4096;
            self->position.components.z.value += self->velocity.z * 4096;
            break;
    }
}
