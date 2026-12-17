#include "ps1_libc.h"
#include "event_scene_views.h"
#include "klaymoor_pokte_states.h"
#include "klaymoor_nino_step_calls.h"
#include "struct_copies.h"
#include "angles.h"
#include "audio_state.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "klaymoor.h"
#include "menu_data.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "shaded_quad.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_model_parts.h"
#include "model_part_group.h"
#include "libgpu.h"
#include "stage_sparks.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"
void ShowPurpleTopLifeGauge();


/* 0x800EC264 */
void Klaymoor_NinoRuins_Init(Actor *self)
{
    KlaymoorData *data = (KlaymoorData *)&self->data;
    EntityStats *stats;
    int areaSignal;
    int life;
    int result;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_klaymoorNinoRuinsCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    *(uint32_t *)data = 0;
    areaSignal = FindAreaSignalForEntity(self, (uint32_t)self->variant);
    data->areaSignal = areaSignal;
    result = FindAreaSignal(0x40, 0x26, 4);
    data->wakeSignal = (char)result;
    ENTITY_START_STATE(self, 1);
    ShowPurpleTopLifeGauge((unsigned char *)self, 3, 5);
}

/* 0x800EE790 */
void Klaymoor_Pokte_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = g_klaymoorPokteCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    life <<= 4;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, 2560);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EC6E4 */
void Klaymoor_NinoRuins_FireBulletVolleys(Actor *self)
{
    char shotsLeft;
    KlaymoorData *data = (KlaymoorData *)&self->data;
    SceneObject *shot;
    int value;
    uint32_t result;
    struct {
        PaddedShortVector localMuzzle;
        PaddedShortVector muzzle;
    } points;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 2;
            result = rand();
            data->volleysLeft = (uint16_t)(uint8_t)g_klaymoorVolleyCounts[result & 7];
            value = rand();
            data->aimLead = 32 - ((uint16_t)value & 0x3f);
            data->timer = 0;
            PlaySoundAt(SOUND_KLAYMOOR_GUN_ATTACK_START, &self->position.coordinates);
        case 1:
            if (data->timer != 0) {
                data->timer--;
                return;
            }
            result = Klaymoor_NinoRuins_AimAheadOfPlayer(self);
            if (result == 0) {
                self->phase++;
                data->shotsLeft = 3;
                data->timer = 0;
                return;
            }
            break;
        case 2:
            /* Fire on the frame after the timer reaches zero. */
            if ((*(signed char *)&self->animationStatus < 0) && (--data->timer == -1)) {
                data->timer = 2;
                shotsLeft = data->shotsLeft - 1;
                data->shotsLeft = shotsLeft;
                if (shotsLeft == 0) {
                    self->animation = 3;
                    self->previousAnimation = ANIMATION_NONE;
                    self->phase++;
                }
                shot = CreateStageObject();
                if (shot != 0) {
                    points.localMuzzle.x = 0;
                    points.localMuzzle.y = 133;
                    points.localMuzzle.z = 0;
                    TransformPointByModelPart(self, 7, &points.localMuzzle, &points.muzzle);
                    shot->flags = 1;
                    shot->type = 9;
                    shot->variant = 0x8d;
                    shot->spawnFlags |= 2;
                    shot->position.components.x.parts.units = (uint16_t)points.muzzle.x;
                    shot->position.components.y.parts.units = (uint16_t)points.muzzle.y;
                    shot->position.components.z.parts.units = (uint16_t)points.muzzle.z;
                    shot->rotation.pitch = data->aimPitch;
                    shot->rotation.heading = self->rotation.heading + (data->aimHeading);
                    shot->rotation.roll = 0;
                    shot->spawn.values.spawnValue = 0x32;
                    shot->spawn.values.spawnValue2 =
                        (uint16_t)g_entityStats[self->type][self->variant].typeValues.klaymoor.bulletDamage;
                    return;
                }
            }
            break;
        case 3:
            if (*(signed char *)&self->animationStatus < 0) {
                data->volleysLeft--;
                if (data->volleysLeft == 0) {
                    self->animation = 4;
                    self->phase++;
                } else {
                    self->phase = 1;
                    data->timer = 2;
                    value = rand();
                    data->aimLead = 32 - ((uint16_t)value & 0x3f);
                }
                return;
            }
            break;
        case 4:
            value = ShortestAngleDelta12(data->aimHeading, 0);
            result = Klaymoor_StepAngle(self, value, 128);
            value = ShortestAngleDelta12(data->aimPitch, 0);
            result |= AddClampedDelta(self, value, 128);
            if ((*(signed char *)&self->animationStatus < 0) && (result == 0)) {
                ENTITY_START_STATE(self, 1);
            }
    }
}

/* 0x800EEAA8 */
void Klaymoor_Pokte_TurnOnCue3(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (scene->cue == 3) {
        switch (scene->cueTime) {
            case 0:
                self->rotation.heading += ANGLE_90;
                self->animation = 7;
                break;
            case 260:
                self->animation = 8;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
                break;
        }
    }
}

uint8_t g_klaymoorVolleyCounts[8] = {
    4, 3, 3, 3, 3, 3, 3, 4,
};

CollisionShape g_klaymoorNinoRuinsCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F45F4 */
CollisionShape g_klaymoorPokteCollisionShape[2] = {
    /* 0 */ { -32, 32, -32, 0, -32, 32 },
    /* 1 */ { -128, 128, -32, 0, -128, 128 },
};

/* 0x800EEB20 */
void Klaymoor_DrawSpriteAbovePart(Actor *self, KlaymoorVariant4Data *unusedStateData)
{
    PaddedShortVector sparklePoint;
    PackedPoint screen;
    PackedPoint corner;
    short depth;
    PartPosition *head;
    short radius;
    int i;
    short angle;
    short rayAngle;
    uint32_t *firstPacket;
    uint32_t *bucket;
    uint32_t *packet;

    head = &((ModelPartGroup *)GetModelPartGroup(self, 0))->positions[2];
    sparklePoint.x = head->x;
    sparklePoint.y = head->y - 88;
    sparklePoint.z = head->z;
    angle = ANGLE_45;
    TransformPlayerRenderVector(&sparklePoint.x, &screen);
    radius = ProjectRenderVector(&head->x, 32, &depth);
    corner.coordinates.x = screen.coordinates.x += 4;
    HookScreenPointMoved(&screen); /* frame interpolation */
    i = 0;
    corner.coordinates.y = screen.coordinates.y - ((radius * 3) >> 3);
    firstPacket = g_nextPacket;
    packet = firstPacket;
    do {
        ((DR_MODE *)packet)->code[0] = 0xe1000200;
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
        packet += GPU_PACKET_WORDS(DR_MODE);
        ((ShadedQuad *)packet)->c3 = 0x38ffffff;
        ((ShadedQuad *)packet)->c2 = 0x38ffffff;
        ((ShadedQuad *)packet)->c1 = 0x38ffffff;
        ((ShadedQuad *)packet)->c0 = 0x38ffffff;
        ((ShadedQuad *)packet)->xy0 = corner.packed.xy;
        ((ShadedQuad *)packet)->xy2 = screen.packed.xy;
        rayAngle = (NEXT_RANDOM2() & 0x1f) + angle + 112;
        angle += 256;
        ((ShadedQuad *)packet)->xy1 =
            (screen.coordinates.x + ((radius * SIN(rayAngle)) >> 12)) |
            ((uint32_t)(screen.coordinates.y - ((radius * *(rcossin_tbl + (rayAngle & ANGLE_MASK) * 2 + 1)) >> 12))
             << 16);
        if (i == 3) {
            corner.coordinates.x = screen.coordinates.x;
            corner.coordinates.y = screen.coordinates.y + ((radius * 3) >> 3);
        } else {
            corner.packed.xy =
                (screen.coordinates.x + ((radius * 3 * SIN(angle)) >> 14)) |
                ((uint32_t)(screen.coordinates.y - ((radius * 3 * *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1)) >> 14))
                 << 16);
        }
        ((ShadedQuad *)packet)->xy3 = corner.packed.xy;
        HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
        ((ShadedQuad *)packet)->tag = PACKET_TAG((ShadedQuad *)packet + 1, 8);
        packet += GPU_PACKET_WORDS(ShadedQuad);
        i++;
    } while (i < 4);
    if (depth < 1) {
        depth = 1;
    }
    bucket = g_orderingTable + depth;
    ((ShadedQuad *)packet - 1)->tag = *bucket | 0x8000000;
    *bucket = PACKET_ADDRESS(firstPacket);
    g_nextPacket = packet;
}
