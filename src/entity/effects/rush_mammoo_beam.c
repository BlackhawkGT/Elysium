#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_resource_sound_dispatch.h"
#include "map_piece.h"
#include "model_animation.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "random.h"
#include "rush_mammoo_beam_motion.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F5C74 */
void RushMammooBeam_QueueGlowSprite(SceneObject *self)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = 0xf00000ff;
    packet[3] = 0x22000000;
    packet[2] = (uint32_t)(uint16_t)self->position.components.x.parts.units |
                ((uint32_t)(int16_t)self->position.components.y.parts.units << 16);
    packet[4] = 0x20000 | (*(uint16_t *)&self->position.components.z.parts.units);
    packet[5] = 0x1000080;
    packet[0] = 0x4000;
    g_nextEffectPacket = packet + 6;
}

/* 0x800F5A30 */
void RushMammooBeam_SpawnExplosionsAndWait(SceneObject *self)
{
    uint32_t random;
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    uint16_t timer;
    switch (self->phase) {
        case 0:
            self->flags &= ~ENTITY_VISIBLE;
            data->extra.timer = 0;
            g_workPoint.parts.x = self->position.components.x.parts.units;
            g_workPoint.parts.y = self->position.components.y.parts.units;
            g_workPoint.parts.z = self->position.components.z.parts.units;
            RushMammooBeam_SpawnExplosion((const struct ShortVector *)&g_workPoint, 160);
            self->phase++;
            break;
        case 1:
            break;
        default:
            return;
    }
    timer = ++data->extra.timer;
    if ((timer & 3) == 0) {
        HeadingVector *point = &g_workPoint;
        uint32_t x = (uint16_t)self->position.components.x.parts.units + 128;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        point->parts.x = x - (random & 0xff);
        point->parts.y = self->position.components.y.parts.units + 128 - ((random >> 8) & 0xff);
        g_randomSeed = random;
        point->parts.z = self->position.components.z.parts.units + 128 - ((random >> 16) & 0xff);
        RushMammooBeam_SpawnExplosion((const struct ShortVector *)&g_workPoint, 64);
    }
    if (data->extra.timer == 8) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F6284 */
void RushMammooBeam_SpawnExplosion(const ShortVector *position, int16_t size)
{
    Model *explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->spawnFlags |= 2;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->position.components.x.parts.units = position->x;
        explosion->position.components.y.parts.units = position->y;
        explosion->position.components.z.parts.units = position->z;
        explosion->spawn.values.spawnValue = size;
        explosion->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800F5E98 */
int16_t RushMammooBeam_IsPlayerInRange(SceneObject *self)
{
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    Player *player = &g_player;
    if (*(signed char *)&player->airborne == 0 &&
        self->position.components.y.parts.units - (int)player->position.components.y.parts.units <= 128) {
        int distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if ((unsigned)data->scale - (unsigned)distance <= 512)
            return 1;
    }
    return 0;
}

/* 0x800F55A4 */
void UpdateRushMammooBeam(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_stageObjectKindStates[self->subtype][self->state](self);
}

void UpdateRushMammooBeam_KimotomaF(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_kimotomaFStageObjectKindStates[self->subtype][self->state](self);
}

/* 0x800F5830 */
void RushMammooBeam_TurnTowardPlayer(SceneObject *self)
{
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    EntityPosition target;
    int delta;
    int pitch;
    short heading;
    self->rotation.roll += 255;
    switch (self->phase) {
        case 0:
            data->anglesData.angles = *(uint32_t *)&self->rotation;
            data->unusedTurnWord = 0;
            data->extra.timer = 0;
            self->subPhase = 1;
            self->phase++;
        case 1: {
            EntityPosition *position;
            target.x.value = g_player.position.components.x.value;
            position = &self->position.coordinates;
            target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
            target.z.value = g_player.position.components.z.value;
            pitch = ANGLE_180 - GetPitchTo(&target, position);
            heading = (short)GetHeadingTo(&target, position);
            data->anglesData.motion.pitch = pitch;
            data->anglesData.motion.heading = heading;
            if (GetDistanceXZ(&target, position) < 2048) {
                self->velocity.z = -2816;
                data->extra.timer = 0;
                self->subPhase = 2;
                self->phase++;
            }
            break;
        }
        case 2: {
            EntityPosition *position;
            target.x.value = g_player.position.components.x.value;
            position = &self->position.coordinates;
            target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
            target.z.value = g_player.position.components.z.value;
            delta = ShortestAngleDelta12(data->anglesData.motion.heading, (short)GetHeadingTo(&target, position));
            if ((uint32_t)((short)delta + 512) > 1024) {
                data->anglesData.motion.pitch += (short)GetClampedAngleDelta(
                    data->anglesData.motion.pitch, (short)(ANGLE_180 - GetPitchTo(&target, position)), 48);
                self->subPhase = 3;
            }
            break;
        }
    }
    RushMammooBeam_Move(self);
    if (++data->extra.timer >= 120) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    RushMammooBeam_QueueGlowSprite(self);
}

/* 0x800F5F0C */
void RushMammooBeam_Move(SceneObject *self)
{
    uint8_t pattern;
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    int collision;
    if (self->subPhase >= 2) {
        self->rotation.pitch = data->anglesData.motion.pitch & ANGLE_MASK;
        self->rotation.heading = data->anglesData.motion.heading & ANGLE_MASK;
    } else {
        switch (data->pattern >> 1) {
            case 0:
                self->velocity.z = -1536;
                if (++data->pattern >= 2) {
                    uint32_t random = NEXT_RANDOM_SEED2(g_randomSeed);
                    g_randomSeed = random;
                    pattern = ((uint8_t)random & 1) + 1;
                    data->pattern = pattern;
                    if (data->flags & 2) {
                        data->pattern = pattern + 2;
                    }
                    data->flags ^= 2;
                    if (data->pattern == 1 &&
                        (self->position.components.y.parts.units - GetEntityFloorHeight((EntityBody *)self)) * 16 >
                            self->velocity.z * 2 - 1024) {
                        data->pattern = 2;
                        data->flags = (data->flags | 1) & 0xfd;
                    }
                    data->pattern <<= 1;
                    PlaySoundAt(0x17b, &self->position.coordinates);
                }
                self->rotation.pitch = data->anglesData.motion.pitch & ANGLE_MASK;
                self->rotation.heading = data->anglesData.motion.heading & ANGLE_MASK;
                break;
            case 1:
                self->velocity.z = -3072;
                if (++data->pattern >= 4) {
                    data->pattern = 0;
                }
                self->rotation.pitch = data->anglesData.motion.pitch + ANGLE_90 & ANGLE_MASK;
                self->rotation.heading = data->anglesData.motion.heading & ANGLE_MASK;
                break;
            case 2:
                self->velocity.z = -3072;
                if (++data->pattern >= 6) {
                    data->pattern = 0;
                    data->flags &= 0xfe;
                }
                self->rotation.pitch = data->anglesData.motion.pitch - ANGLE_90 & ANGLE_MASK;
                self->rotation.heading = data->anglesData.motion.heading & ANGLE_MASK;
                break;
            case 3:
                self->velocity.z = -3072;
                if (++data->pattern >= 8) {
                    data->pattern = 0;
                }
                self->rotation.pitch = data->anglesData.motion.pitch & ANGLE_MASK;
                self->rotation.heading = data->anglesData.motion.heading + ANGLE_90 & ANGLE_MASK;
                break;
            case 4:
                self->velocity.z = -3072;
                if (++data->pattern >= 10) {
                    data->pattern = 0;
                }
                self->rotation.pitch = data->anglesData.motion.pitch & ANGLE_MASK;
                self->rotation.heading = data->anglesData.motion.heading - ANGLE_90 & ANGLE_MASK;
                break;
        }
    }
    MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z);
    if (self->subPhase != 0) {
        collision = TestEntityMapCollision((EntityBody *)self);
        if (collision != 0) {
            QueueMapPieceHit(collision, 0x1000);
            if (self->subPhase == 3) {
                MoveEntityWithMapCollision((EntityBody *)self);
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        }
    }
}

/* 0x800F6238 */
int GetClampedAngleDelta(unsigned from, unsigned to, int step)
{
    int delta = ShortestAngleDelta12(from, to);
    if (delta >= step) {
        return step;
    }
    if (delta <= -step) {
        return -step;
    }
    return delta;
}

/* 0x800F5D60 */
void RushMammooBeam_AddHitSphere(SceneObject *self)
{
    RushMammooBeamData *data = (RushMammooBeamData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.point.x, &data->hit, ((unsigned)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | 0x30,
                 g_entityStats[52][2].shotDamage | 0x1a0000);
}

/* 0x800F5CD8 */
void RushMammooBeam_AddHitSphereAtPlayer(SceneObject *self)
{
    RushMammooBeamData *data = (RushMammooBeamData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    g_workPoint.parts.x = g_player.position.components.x.parts.units;
    g_workPoint.parts.y = g_player.position.components.y.parts.units - 64;
    g_workPoint.parts.z = g_player.position.components.z.parts.units;
    AddHitSphere(&g_workPoint.point.x, &data->hit, ((unsigned)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | 0x80,
                 HIT_ATTACK | 0x28);
}

/* 0x800F5DEC */
void RushMammooBeam_QueueGraySprite(SceneObject *self)
{
    uint32_t *packet = g_nextEffectPacket;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    packet[1] = 0xf8606060;
    packet[3] = 0x22000000;
    packet[2] = g_workPointWord;
    packet[4] = (uint16_t)g_workPoint.parts.z | 0x1010000;
    packet[5] = RUSH_MAMMOO_BEAM_DATA(self)->scale | (RUSH_MAMMOO_BEAM_DATA(self)->scale << 16);
    packet[0] = (g_frameCounter & 0x3f) << 16 | 0x200100e;
    packet[6] = 0x7c9120e0;
    packet[7] = 0x2f3fff;
    packet += 8;
    g_nextEffectPacket = packet;
}

/* 0x800F5630 */
void RushMammooBeam_Icefield_InitShot(SceneObject *self)
{
    Model *model;
    if (!AttachEntityModelDefault(self)) {
        RemoveObject(self);
        return;
    }
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->flags |= ENTITY_VISIBLE;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->velocity.z = -1536;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->collisionShape = &g_rushMammooBeamCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->type = 0x20;
        model->subtype = 2;
        model->variant = 0;
        model->spawnFlags |= 6;
        /* The original copies x into all three coordinates. */
        model->position.components.x.parts.units = self->position.components.x.parts.units;
        model->position.components.y.parts.units = self->position.components.x.parts.units;
        model->position.components.z.parts.units = self->position.components.x.parts.units;
        model->spawn.owner = (EntityBody *)self;
    }
    self->scale.z = 0;
    self->scale.y = 0;
    self->scale.x = 0;
    PlaySoundAt(SOUND_RUSH_MAMMOO_BEAM_FIRE, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F5B7C */
void RushMammooBeam_Icefield_InitBlastWave(SceneObject *self)
{
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->collisionShape = 0;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->scale = 384;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F57AC */
void RushMammooBeam_Icefield_GrowShotIn(SceneObject *self)
{
    short scale;
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    self->rotation.roll += 255;
    scale = g_sinTable64[data->extra.timer] >> 4;
    self->scale.z = scale;
    self->scale.y = scale;
    self->scale.x = scale;
    data->extra.timer++;
    if (data->extra.timer >= 16) {
        data->extra.timer = 0;
        self->scale.z = 512;
        self->scale.y = 512;
        self->scale.x = 512;
        self->step = 1;
    }
}

/* 0x800F5BE0 */
void RushMammooBeam_Icefield_ExpandBlastWave(SceneObject *self)
{
    RushMammooBeamData *data = RUSH_MAMMOO_BEAM_DATA(self);
    data->scale += 80;
    if (RushMammooBeam_IsPlayerInRange(self))
        RushMammooBeam_AddHitSphereAtPlayer(self);
    RushMammooBeam_QueueGraySprite(self);
    if (data->scale >= 4096)
        ENTITY_START_STATE(self, 2);
}

/* 0x800F5728 */
void RushMammooBeam_Icefield_RunShotStep(SceneObject *self)
{
    if (RUSH_MAMMOO_BEAM_DATA(self)->hit.flags && self->step != 2) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    g_rushMammooBeamSteps[self->step](self);
    if (self->step != 2)
        RushMammooBeam_AddHitSphere(self);
}
