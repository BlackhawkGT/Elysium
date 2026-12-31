#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "gemeinschaft_glyde_car_shot.h"
#include "hit_record.h"
#include "missile_calinca_states.h"
#include "packet_tags.h"
#include "player.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "weapon_functions.h"

/* 0x800FD88C */
CollisionShape g_missileCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F6190 */
uint32_t GemeinschaftGlydeCarShot_LaunchMissile(SceneObject *self, HitRecord *hit)
{
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    hit->flags = 0;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->velocity.z = -4096;
    *(NeighborPosition *)&self->previousPosition = *(NeighborPosition *)&self->position;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    self->collisionShape = &g_missileCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_MISSILE_LAUNCH, &self->position.coordinates);
    ++self->state;
    QueueSpriteAtObject(self);
    return 0;
}

/* 0x800F6254 */
uint32_t GemeinschaftGlydeCarShot_FlyMissile(SceneObject *self, HitRecord *hit)
{
    uint32_t size;
    uint32_t sphere;
    uint32_t indexBits;
    EffectSprite *packet;
    EntityRotation *rotation;
    RecoveredShortVector3 position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    self->previousPosition = self->position.coordinates;
    rotation = &self->rotation;
    SAVE_PREVIOUS_FACING(self);
    if (self->entityCollision != 0) {
        return 4;
    }
    if ((hit->flags & HIT_TOUCH) != 0) {
        return 1;
    }
    /* The flight timer is read and decremented as an unsigned halfword. */
    if (--*(uint16_t *)&self->spawn.values.spawnValue != 0) {
        MovePositionByRotation(&self->position.coordinates, rotation, 0, 0, self->velocity.z);
        size = (self->variant & 3) * 8 + 32;
        if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, size) != 0) {
            return 3;
        }
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = 0x2c808080;
        packet->xy =
            (uint16_t)self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
        packet->z = self->position.components.z.parts.units;
        /* The next sprite slot gets the same uv2 and uv3. */
        packet[1].uv2 = 0x7fc0;
        packet->uv2 = 0x7fc0;
        packet->uv0Clut = 0x7cd060c0;
        packet->uv1Tpage = 0x2f60df;
        packet[1].uv3 = 0x7fdf;
        packet->uv3 = 0x7fdf;
        packet->sizeAngle =
            ((*(uint16_t *)&self->spawn.values.spawnValue * 256) & 0xfff) << 16 | (self->variant & 3) * 16 + 24;
        packet->x3y3 = 0;
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
        hit->flags = 0;
        hit->x = self->previousPosition.x.parts.units;
        hit->z = self->previousPosition.z.parts.units;
        g_nextEffectPacket += 10;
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

/* 0x800F609C */
void UpdateGemeinschaftGlydeCarShot(SceneObject *self)
{
    uint32_t result;
    uint32_t mapHit;
    result = g_gemeinschaftGlydeCarShotStates[self->state](self, HIT_RECORD_DATA(self));
    switch (result) {
        case 0:
            mapHit = TestEntityMapCollision(self);
            if ((int)mapHit < 0) {
                QueueMapPieceHit(mapHit, (uint16_t)self->spawn.values.spawnValue2 << 4);
                MoveEntityWithMapCollision((struct EntityBody *)self);
                ReplaceObjectWithStageUnit(self, 0);
                return;
            }
            if ((self->variant & 0x80) == 0) {
                QueueCollisionBody(self);
                return;
            }
            break;
        case 2:
            ReplaceObjectWithStageUnit(self, 1);
            return;
        case 3:
            RemoveObject(self);
        case 1:
        case 4:
            ReplaceObjectWithCommonUnit(self, 0);
    }
}
