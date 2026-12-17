#include "frame_counter.h"
#include "shield_arm_shield.h"
#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "colors.h"
#include "crusher_blast_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "explosion_work.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "models_misc.h"
#include "pickup_geometry.h"
#include "player_position_words.h"
#include "player_status_spark_work.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_geometry_packets.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "pickup_tables.h"
#include "sound_names.h"

/* 0x800D1A58 */
void DoubleSwingingDoor_Swing(Model *self)
{
    int step;
    short openAngle;
    uint32_t heading;
    EntityPosition target;
    Player *player = &g_player;
    if ((self->variant & 1) == 0) {
        step = self->step;
        switch (step) {
            case 0:
                break;
            case 1:
                if (self->phase == 0) {
                    PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, 0);
                    self->phase++;
                }
                target.x.value = (player->partPositions[4].x << 16) >> g_mapScaleShift;
                target.y.value = (player->partPositions[4].y << 16) >> g_mapScaleShift;
                target.z.value = (player->partPositions[4].z << 16) >> g_mapScaleShift;
                heading = GetHeadingTo(&self->position.coordinates, &target);
                openAngle = 960 - ((uint16_t)heading & 0x3ff);
                if (openAngle > SWINGING_DOOR_DATA(self)->openAngle) {
                    SWINGING_DOOR_DATA(self)->openAngle = openAngle;
                    self->rotation.heading = SWINGING_DOOR_DATA(self)->closedHeading - openAngle & ANGLE_MASK;
                }
                break;
            case 2:
                self->turnSpeed += self->turnAcceleration;
                SWINGING_DOOR_DATA(self)->openAngle += self->turnSpeed;
                if (SWINGING_DOOR_DATA(self)->openAngle < 0) {
                    SWINGING_DOOR_DATA(self)->openAngle = 0;
                    if (self->subPhase == 0) {
                        self->turnSpeed = -(self->turnSpeed >> 1);
                        self->turnAcceleration = (short)self->turnAcceleration * 7;
                        PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, 0);
                    } else {
                        self->step = 0;
                    }
                    self->subPhase++;
                }
                self->rotation.heading =
                    SWINGING_DOOR_DATA(self)->closedHeading - SWINGING_DOOR_DATA(self)->openAngle & ANGLE_MASK;
                break;
            case 3:
                self->turnSpeed += self->turnAcceleration;
                SWINGING_DOOR_DATA(self)->openAngle += self->turnSpeed;
                self->rotation.heading =
                    SWINGING_DOOR_DATA(self)->closedHeading - SWINGING_DOOR_DATA(self)->openAngle & ANGLE_MASK;
                if (self->turnSpeed < 0) {
                    self->step = 2;
                    self->turnSpeed = 0;
                    *(short *)&self->turnAcceleration = -3;
                    return;
                }
                break;
        }
        return;
    }
}

/* 0x800D1460 */
void QueueDroppedPickupGeometry(Model *self, DroppedPickupData *data)
{
    PickupGeometryPacket *packet;
    g_pulsingShapesEnd->settings =
        *(signed char *)&self->spawn.settings.spawnSetting | data->colorIndex << 8 | data->riseSpeed << 16;
    packet = (PickupGeometryPacket *)g_pulsingShapesEnd;
    packet->xy = (uint32_t)(uint16_t)self->position.components.x.parts.units |
                 (uint32_t)(self->position.components.y.parts.units + (short)data->bobOffset) << 16;
    packet->z = (uint16_t)self->position.components.z.parts.units;
    packet->angleAndHeight = DROPPED_PICKUP_GEOMETRY_DATA(data)->words.angleAndHeight;
    packet->unused = 0;
    g_pulsingShapesEnd = (PulsingShape *)(packet + 1);
}

/* 0x800D37B8 */
void Explosion_StartParticle(Model *self, ExplosionWork *data)
{
    int i;
    uint32_t random;
    i = 0;
    do {
        switch (data->framesLeft[i]) {
            case 0:
                data->framesLeft[i] = 6;
                random = NEXT_RANDOM2();
                data->angle[i] = (random & 3) + 4;
                random = NEXT_RANDOM2();
                data->size[i] = (random & 3) + 17;
                random = NEXT_RANDOM2();
                data->spread[i] = (random & 1) + 2;
                return;
        }
        i++;
    } while (i < 4);
}

/* 0x8010A040 */
void ShieldArmShield_Init(Model *self, ShieldArmShieldWork *data)
{
    unsigned int count;
    uint32_t random;
    count = 0;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->fields.shrinkTimer = 3;
    data->fields.frame = g_frameCounter & 0x1ff;
    data->fields.soundTimer = 21;
    do {
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        data->fields.angles[count] = random & ANGLE_MASK;
        g_randomSeed = random;
        count++;
    } while (count < 48);
    DrawShieldArmShield(self, data);
    PlaySoundAtPlayer(SOUND_SHIELD_ARM_RAISE);
    self->state++;
}

/* 0x800D60AC */
void PlayerStatusSparks_Init(Model *self, PlayerStatusSparkWork *data)
{
    Player *player = &g_player;
    int value;
    uint32_t seed;
    value = 0;
    do {
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = seed;
        data->ang[value] = seed & 0x3f;
        value++;
    } while (value < 16);
    data->n = 8;
    value = DrawPlayerStatusSparks(self, data);
    if ((player->status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_BUSTER_WEAKENED | PLAYER_ON_FREEZING_FLOOR |
                           PLAYER_ON_HOT_FLOOR | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
        if (value == 0) {
            player->tint = COLOR_NEUTRAL;
        } else if (value == 1) {
            player->tint = 0xa0c0;
        } else {
            player->tint = 0xc0ff;
            PlaySoundAtPlayer(SOUND_PLAYER_STATUS_SPARKS);
        }
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) == 0) {
        self->state += 2;
        return;
    }
    self->state++;
}

/* 0x800D0FB4 */
void FloatPickupTowardPlayer(Model *self, DroppedPickupData *data)
{
    int16_t velocity;
    int hit;
    EntityBody *player;
    if (self->airborne) {
        self->velocity.y += 48;
        data->bobPhase = 0;
        data->bobOffset = 0;
    } else {
        data->bobPhase = (data->bobPhase + 1) & 63;
        data->bobOffset = (g_cosTable64[(int16_t)data->bobPhase] >> 8) - 8;
    }
    if ((uint16_t)(self->velocity.y | self->velocity.z)) {
        MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        PullPickupTowardPlayer(self, data);
        hit = 1;
    } else
        hit = PullPickupTowardPlayer(self, data);
    if (hit != 0 && TestEntityMapCollision(self) < 0 &&
        ReflectAnglesOnCollision(&self->rotation, MoveEntityWithMapCollision((EntityBody *)self))) {
        velocity = self->velocity.y;
        if ((velocity < 0 ? -velocity : velocity) > 64) {
            self->airborne = 1;
            self->velocity.y = -(self->velocity.y >> 1);
        } else {
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    player = (EntityBody *)&g_player;
    if (GetEntityDistance((EntityBody *)self, player) < 160) {
        self->rotation.heading = (uint16_t)GetHeadingTo(&self->position.coordinates, &player->position.coordinates);
        self->velocity.z = 576;
    } else
        self->velocity.z = 0;
    {
        uint16_t height = data->height;
        uint8_t riseSpeed = *(uint8_t *)&data->riseSpeed;
        data->spinAngle = 0;
        height += 128;
        data->height = height - (signed char)riseSpeed * 16;
    }
}

#include "packet_tags.h"
#include "player_struct.h"
#include "player_status_trail_work.h"

/* 0x800D3880 */
void Explosion_DrawParticles(Model *self, ExplosionWork *data, int size)
{
    uint32_t *packet;
    int i;
    uint32_t v;
    int a;
    uint32_t halfColor;
    int b;
    packet = g_nextEffectPacket;
    for (i = 0; i < 4; i++) {
        a = data->framesLeft[i];
        if (a != 0) {
            v = ((uint32_t)a << 20) | ((uint32_t)a << 12) | ((uint32_t)a << 4);
            halfColor = v >> 1;
            packet[1] = halfColor | 0xf8000000;
            packet[3] = v | 0x22000000;
            packet[9] = v | 0xf8000000;
            packet[11] = halfColor | 0x22000000;
            packet[2] = packet[10] = (uint16_t)self->position.components.x.parts.units |
                                     (uint32_t)self->position.components.y.parts.units << 16;
            packet[4] = packet[12] = (uint16_t)self->position.components.z.parts.units | 0x1020000;
            a = (int32_t)((uint32_t)size * (uint32_t)(int32_t)data->size[i]) >> 2;
            packet[5] = packet[13] = (uint32_t)a << 16 | a;
            a = data->spread[i];
            b = data->angle[i] + a;
            packet[0] = (uint32_t)(b - a) | (uint32_t)b << 8 | (uint32_t)(g_frameCounter & 0x3f) << 16;
            packet[8] = (uint32_t)b | (uint32_t)(b + a) << 8 | (uint32_t)(g_frameCounter & 0x3f) << 16;
            packet[6] = ((uint16_t *)data->texture)[5] << 16 | 0x20e0;
            packet[14] = ((uint16_t *)data->texture)[5] << 16 | 0x3fe0;
            packet[7] = ((uint16_t *)data->texture)[4] << 16 | 0x3fff;
            packet[15] = ((uint16_t *)data->texture)[4] << 16 | 0x20ff;
            FIEffectPlacePair(packet, 8, 8 + 2 * i, data->framesLeft[i] == 6); /* frame interpolation */
            data->framesLeft[i]--;
            data->angle[i] += 3;
            packet += 16;
        }
    }
    g_nextEffectPacket = packet;
}

/* 0x800D75D4 */
void PlayerStatusTrails_FadeOut(Model *self, PlayerStatusTrailWork *trail)
{
    Player *player = &g_player;
    switch (self->variant) {
        case 0:
        case 1:
            if (--trail->count < 0) {
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                RemoveModel(self);
                return;
            }
            break;
        case 2:
            if (--trail->count < 0 || (player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) != 0) {
                player->status &= (PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_FREEZING_EFFECT_SHOWN |
                                   PLAYER_BURNING_EFFECT_SHOWN | PLAYER_NUMB_EFFECT_SHOWN);
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                RemoveModel(self);
                return;
            }
            /* Each step of the count adds 8 to red and green and takes 8 from blue. */
            player->tint = PLAYER_STATUS_TRAIL_BASE_COLOR + trail->count * 0x808 - trail->count * 0x80000;
            break;
    }
    DrawPlayerStatusTrails(self, trail);
}

/* 0x800D3588 */
void DrawExplosion(Model *self, ExplosionWork *data, uint32_t size)
{
    uint32_t *packet;
    uint32_t brightness;
    uint32_t color;
    uint32_t e;
    uint32_t i;
    packet = g_nextEffectPacket;
    brightness = data->brightness;
    color = (brightness << 19) | (brightness << 11) | (brightness << 3);
    for (i = 0; i < 32; i += 4) {
        e = (i << 8) + 0x400;
        packet[1] = color | 0xf8000000;
        packet[3] = color | 0x22000000;
        packet[2] = *(uint16_t *)&self->position.components.x.parts.units |
                    (uint32_t)self->position.components.y.parts.units << 16;
        packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x30000;
        packet[5] = (size << 18) | (size << 2);
        packet[0] = i | e | ((g_frameCounter & 0x3f) << 16) | 0x02000000;
        FIEffectPlace(packet, i >> 2, 0); /* frame interpolation */
        if (i < 16) {
            packet[6] = ((uint16_t *)data->texture)[3] << 16 | 0x2000 | (i * 8 + 0x60);
            packet[7] = ((uint16_t *)data->texture)[2] << 16 | 0x3f00 | (i * 8 + 0x7f);
        } else {
            packet[6] = ((uint16_t *)data->texture)[3] << 16 | 0x3f00 | ((0x1c - i) * 8 + 0x60);
            packet[7] = ((uint16_t *)data->texture)[2] << 16 | 0x2000 | ((0x1c - i) * 8 + 0x7f);
        }
        packet += 8;
    }
    packet[1] = ((brightness << 19 | brightness << 9 | brightness << 3) & *(uint32_t *)data->texture) | 0xf0000000;
    packet[3] = 0x22000000;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[5] = size * 0x50000 | size * 4;
    packet[0] = 0x4000;
    packet[7] = ((brightness << 19 | brightness << 10 | brightness << 3) & *(uint32_t *)data->texture) | 0xf0000000;
    packet[9] = brightness << 19 | 0x22000000 | brightness << 10 | brightness << 3;
    packet[8] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[10] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[11] = size << 18;
    packet[6] = 0x4000;
    packet += 12;
    g_nextEffectPacket = packet;
}
