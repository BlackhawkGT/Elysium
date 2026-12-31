#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "nino_defense_gun_shell.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

/* 0x80104D70 */
CollisionShape g_ninoDefenseGunShellCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F20A0 */
uint32_t NinoDefenseGunShell_LaunchMissile(SceneObject *missile, HitRecord *hit)
{
    int speedLevel;
    missile->flags &= ~ENTITY_VISIBLE;
    missile->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    hit->flags = 0;
    speedLevel = (missile->variant << 6) & 0x300;
    missile->velocity.z = -1792 - speedLevel;
    SCENE_OBJECT_DATA(missile)->velocity.xy = 0;
    missile->previousPosition = missile->position.coordinates;
    MovePositionByRotation(&missile->previousPosition, &missile->rotation, 0, 0, -missile->velocity.z * 2);
    missile->collisionShape = &g_ninoDefenseGunShellCollisionShape;
    missile->entityCollision = 0;
    PlaySoundAt(SOUND_NINO_DEFENSE_GUN_FIRE, &missile->position.coordinates);
    missile->state++;
    if (IsOffScreenAndFar(&missile->position.coordinates, 0) == 0) {
        QueueSpriteAtObject(missile);
    }
    return 0;
}

/* 0x800F2188 */
uint32_t NinoDefenseGunShell_FlyMissile(SceneObject *self, HitRecord *hit)
{
    EntityPosition *position;
    uint32_t size;
    PaddedShortVector point;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EffectSprite *packet;
    position = &self->position.coordinates;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->entityCollision != 0 || (hit->flags & (HIT_TOUCH | HIT_BODY)) != 0) {
        return 1;
    }
    (*(uint16_t *)&self->spawn.values.spawnValue)--;
    if ((uint16_t)self->spawn.values.spawnValue != 0) {
        MovePositionByRotation(position, &self->rotation, 0, 0, self->velocity.z);
        size = (self->variant & 3) * 8 + 32;
        if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, size) != 0) {
            return 3;
        }
        if (IsOffScreenAndFar(position, 0) == 0) {
            packet = (EffectSprite *)g_nextEffectPacket;
            packet->colorCode = 0x2e808080;
            packet->xy =
                (uint16_t)self->position.components.x.parts.units | (self->position.components.y.parts.units << 16);
            packet->z = self->position.components.z.parts.units;
            /* The next sprite slot gets the same uv2 and uv3. */
            packet[1].uv2 = 0x7fc0;
            packet->uv2 = 0x7fc0;
            packet->uv0Clut = 0x7dd060c0;
            packet->uv1Tpage = 0x2f60df;
            packet[1].uv3 = 0x7fdf;
            packet->uv3 = 0x7fdf;
            packet->sizeAngle =
                (((uint16_t)self->spawn.values.spawnValue * 256) & 0xfff) << 16 | ((self->variant & 3) * 16 + 24);
            packet->x3y3 = 0;
            g_nextEffectPacket += 10;
        }
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        hit->flags = 0;
        hit->x = self->previousPosition.x.parts.units;
        hit->z = self->previousPosition.z.parts.units;
        AddHitSphere(&point.x, hit, ((uint32_t)self->index << 24) | (((size >> 2) | 0xc00000) & 0x00ffffff),
                     (uint16_t)self->spawn.values.spawnValue2 | (HIT_ATTACK | HIT_FROM_PLAYER));
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 2;
}

/* 0x800F23C4 */
void NinoDefenseGunShell_RemoveAfterFlight(SceneObject *self, int mode)
{
    RemoveObject(self);
}

/* 0x800F23A4 */
void NinoDefenseGunShell_RemoveOnHit(SceneObject *self, int mode)
{
    RemoveObject(self);
}

/* Object type 0x11 is the Nino defense gun's shell. */
/* 0x800F1FB0 */
void UpdateNinoDefenseGunShell(SceneObject *self)
{
    int mapHit;
    switch ((int)g_ninoDefenseGunShellStates[self->state](self, HIT_RECORD_DATA(self))) {
        case 0:
            mapHit = TestEntityMapCollision(self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, (uint16_t)self->spawn.values.spawnValue2);
                MoveEntityWithMapCollision((EntityBody *)self);
                NinoDefenseGunShell_RemoveAfterFlight(self, 0);
            }
            break;
        case 1:
            NinoDefenseGunShell_RemoveOnHit(self, 0);
            break;
        case 2:
            NinoDefenseGunShell_RemoveAfterFlight(self, 1);
            break;
        case 3:
            RemoveObject(self);
            break;
    }
}
