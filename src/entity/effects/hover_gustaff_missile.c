#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "hover_gustaff_lock_on.h"
#include "hover_gustaff_missile_calls.h"
#include "hover_gustaff_missile_data.h"
#include "hover_gustaff_missile_draw.h"
#include "hover_gustaff_missile_steps.h"
#include "main_flow_functions.h"
#include "main_resource_release.h"
#include "map_piece.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x80106F60 */
CollisionShape g_hoverGustaffMissileCollisionShape = { -96, 96, -64, 0, -96, 96 };

extern SceneObjectFunc g_hoverGustaffMissileSaulKadaRuinsStates[];

/* 0x800EE114 */
void QueueTintedQuadAtObject(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    HomingOrbData *data = HOMING_ORB_DATA(self);
    EffectSprite *packet;
    unsigned shade;
    int frameLeft;
    int frameRight;

    frameLeft = self->spawn.values.spawnValue2;
    frameRight = frameLeft + 31;
    shade = (uint8_t)data->brightness;
    shade |= (shade << 16 | shade << 8);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = shade | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffff);
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = frameLeft | 0x7dd14000;
    packet->uv1Tpage = frameRight | 0x2f4000;
    packet->uv2 = frameLeft | 0x5f00;
    packet->uv3 = frameRight | 0x5f00;
    packet->sizeAngle = (int16_t)data->fade;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
    self->spawn.values.spawnValue2 = (*(uint16_t *)&self->spawn.values.spawnValue2 + 0x20) & 0xff;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = shade | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffff);
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = 0x7dd02020;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = (int16_t)data->fade / 2;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800FA774 */
void HoverGustaffMissile_DrawAndHitSegments(SceneObject *self)
{
    HoverGustaffMissileData *data;
    EffectSprite *packet;
    short i;
    short flame;
    int hitKind;
    short part;
    uint16_t spread;
    uint32_t frameLeft;
    int frameRight;
    ShortVector point;
    int textureTop;
    int textureBottom;

    data = HOVER_GUSTAFF_MISSILE_DATA(self);
    textureTop = 0x40;
    textureBottom = 0x5f;
    i = 0;
    do {
        flame = i / 3;
        part = i % 3;
        frameLeft = data->modes.saulKada.flames[flame].frameU;
        frameRight = frameLeft + 31;
        if (!part) {
            data->modes.saulKada.flames[flame].frameU += 0x20;
            if (data->modes.saulKada.flames[flame].size > 1 &&
                data->modes.saulKada.spread > data->modes.saulKada.flames[flame].shrinkDelay + 240) {
                data->modes.saulKada.flames[flame].size--;
            }
        }
        spread = data->modes.saulKada.spread;
        if (data->modes.saulKada.spread > 16) {
            spread = 16;
        }
        point.x = g_hoverGustaffMissileFlameDirections[i].x * spread + self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units - (data->modes.saulKada.flames[flame].size >> 1) - 16;
        point.z = ((uint16_t *)g_hoverGustaffMissileFlameDirections)[i * 2 | 1] * spread +
                  self->position.components.z.parts.units;
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = 0x2e606060;
        packet->xy = ((point.y & 0xffff) << 16) | (point.x & 0xffff);
        packet->z = point.z & 0xffff;
        packet->uv0Clut = (textureTop << 8) | 0x7cd20000 | frameLeft;
        packet->uv1Tpage = (textureTop << 8) | 0x2f0000 | frameRight;
        packet->uv2 = (textureBottom << 8) | frameLeft;
        packet->uv3 = (textureBottom << 8) | frameRight;
        packet->sizeAngle = data->modes.saulKada.flames[flame].size;
        packet->x3y3 = 0;
        g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
        if (data->modes.saulKada.flames[flame].size < 64) {
            hitKind = HIT_ATTACK;
        } else {
            hitKind = HIT_ATTACK | HIT_KNOCKDOWN;
        }
        AddHitSphere(&point.x, &data->modes.saulKada.hit,
                     (self->index << 24) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) |
                         (data->modes.saulKada.flames[flame].size >> 2),
                     hitKind | HIT_FIRE | self->spawn.values.spawnValue);
        i++;
    } while (i < 13);
    if (data->modes.saulKada.spread == 420) {
        self->state = 2;
        return;
    }
    data->modes.saulKada.spread++;
}

/* 0x800FAA10 */
void HoverGustaffMissile_SpawnSmokePuff(SceneObject *self, uint16_t size)
{
    Unit *unit = CreateCommonUnit();
    if (unit) {
        unit->flags = 3;
        unit->type = 0;
        unit->spawnFlags |= 2;
        unit->variant = 3;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = size;
    }
}

/* 0x800FAC0C */
void HoverGustaffLockOn_SaulKadaRuins_InitHoming(SceneObject *self)
{
    HoverGustaffMissileData *data = HOVER_GUSTAFF_MISSILE_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        self->state = 3;
        return;
    }
    self->collisionShape = &g_hoverGustaffLockOnCollisionShape;
    self->airborne = 1;
    self->flags |= ENTITY_VISIBLE;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->spawn.spawnSettings = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -1536;
    data->modes.homing.timer = 0;
    data->modes.homing.hit.x = self->previousPosition.x.parts.units;
    data->modes.homing.hit.z = self->previousPosition.z.parts.units;
    data->modes.homing.hit.flags = 0;
    HoverGustaffMissile_SpawnSmokePuff(self, 192);
    self->state = 1;
}

/* 0x800FA458 */
void HoverGustaffMissile_SaulKadaRuins_Init(SceneObject *self)
{
    int i;
    HoverGustaffMissileData *data = HOVER_GUSTAFF_MISSILE_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        self->state = 2;
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->collisionShape = &g_hoverGustaffMissileCollisionShape;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    data->modes.saulKada.spread = 0;
    for (i = 0; i < 5; i++) {
        data->modes.saulKada.flames[i].shrinkDelay = NEXT_RANDOM2() & 0x1f;
        data->modes.saulKada.flames[i].size = (NEXT_RANDOM2() & 0x3f) + 112;
        data->modes.saulKada.flames[i].frameU = i << 5;
    }
    self->state = 1;
    self->step = 0;
}

/* 0x800FA5E8 */
void HoverGustaffMissile_SaulKadaRuins_FlyUntilImpact(SceneObject *self)
{
    EntityPosition *position;
    HoverGustaffMissileData *data;
    short damage;
    uint32_t collision;
    PaddedShortVector point;

    position = &self->position.coordinates;
    data = HOVER_GUSTAFF_MISSILE_DATA(self);
    MovePositionAtHeading(position, self->rotation.heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if ((g_frameCounter & 1) != 0) {
        HoverGustaffMissile_SpawnSmokePuff(self, 128);
    }
    damage = self->spawn.values.spawnValue;
    data->modes.saulKada.hit.x = self->previousPosition.x.parts.units;
    data->modes.saulKada.hit.z = self->previousPosition.z.parts.units;
    data->modes.saulKada.hit.flags = 0;
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    collision = TestEntityMapCollision((EntityBody *)self);
    if ((int)collision < 0 || (data->modes.saulKada.hit.flags & HIT_TOUCH) != 0) {
        QueueMapPieceHit(collision, damage);
        StartCameraShakeAt(8192, 1024, 256, 4096, position);
        self->step = 2;
        self->flags &= ~ENTITY_VISIBLE;
    } else {
        self->previousPosition = self->position.coordinates;
        SAVE_PREVIOUS_FACING(self);
        AddHitSphere(&point.x, &data->modes.saulKada.hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                     damage | (HIT_ATTACK | HIT_KNOCKDOWN | HIT_FIRE));
    }
}

/* 0x800FA550 */
void HoverGustaffMissile_SaulKadaRuins_RunStep(SceneObject *self)
{
    ENTITY_HANDLER(self, g_hoverGustaffMissileSaulKadaRuinsSteps, step)(self);
}

/* 0x800FA58C */
void HoverGustaffMissile_SaulKadaRuins_WaitThenAppear(SceneObject *self)
{
    HoverGustaffMissileData *data = HOVER_GUSTAFF_MISSILE_DATA(self);
    data->modes.saulKada.spread++;
    if (data->modes.saulKada.spread > 5) {
        self->step = 1;
        self->flags |= ENTITY_VISIBLE;
        data->modes.saulKada.spread = 0;
        HoverGustaffMissile_SpawnSmokePuff(self, 192);
    }
}

/* 0x800FA41C */
void UpdateHoverGustaffMissile_SaulKadaRuins(SceneObject *self)
{
    ENTITY_HANDLER(self, g_hoverGustaffMissileSaulKadaRuinsStates, state)(self);
}
