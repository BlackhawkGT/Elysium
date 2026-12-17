#include "collision_shape.h"
#include "pl00r01.h"
#include "struct_copies.h"
#include "flag_names.h"
#include "sound_names.h"

/* 0x8010D004 */
void UpdateUnusedThrownShot(UnusedThrownShot *self)
{
    int floorHeight;

    self->body.previousPosition = self->body.position.coordinates;
    SAVE_PREVIOUS_FACING(&self->body);
    g_unusedThrownShotStates[self->body.state](self);
    if (self->body.airborne == 0) {
        floorHeight = Pl00R01GetEntityFloorHeight(&self->body) - self->body.collisionShape->maxY;
        if (self->body.position.components.y.parts.units < floorHeight - 48) {
            self->body.airborne = 1;
        } else {
            self->body.position.components.y.value = floorHeight << 16;
        }
    }
}

/* 0x8010D240 */
void UnusedThrownShot_BounceUntilLifted(UnusedThrownShot *self)
{
    int speed;

    if (self->body.airborne != 0) {
        self->body.velocity.y += 48;
    }
    if ((self->body.velocity.y | self->body.velocity.z) != 0) {
        Pl00R01MoveEntityLocal(self, self->body.velocity.x, self->body.velocity.y, self->body.velocity.z);
        if (Pl00R01TestEntityMapCollision(self) < 0) {
            if (Pl00R01ReflectAnglesOnCollision(&self->body.rotation, Pl00R01MoveEntityWithMapCollision(self)) != 0) {
                speed = self->body.velocity.y;
                if (speed < 0) {
                    speed = -speed;
                }
                if (speed > 64 || self->body.velocity.z >= 17) {
                    self->body.airborne = 1;
                    self->body.velocity.y = -(self->body.velocity.y >> 1);
                    self->body.velocity.z >>= 1;
                } else {
                    self->body.velocity.z = 0;
                    self->body.velocity.y = 0;
                    self->body.airborne = 0;
                }
            }
        }
    }
    if (Pl00R01TryPlayerLiftEntity(self, 0) != 0) {
        self->body.state++;
    }
}

/* 0x8010D370 */
void UnusedThrownShot_Carried(UnusedThrownShot *self)
{
    int release;

    Pl00R01PlaceLiftedEntity(self);
    release = Pl00R01GetLiftedEntityRelease(self);
    if (release == 0) {
        return;
    }
    if (release == 1) {
        self->body.velocity.x = 0;
        self->body.velocity.z = -2048;
    } else {
        self->body.velocity.x = 0;
        self->body.velocity.z = 0;
    }
    self->body.velocity.y = -512;
    self->body.state++;
}

/* 0x8010D3D8 */
void UnusedThrownShot_FlyUntilHit(UnusedThrownShot *self)
{
    ShortVector position;

    if (self->body.entityCollision == 0 && (self->hit & 0x20000) == 0) {
        self->body.velocity.y += 48;
        Pl00R01MovePositionByRotation(&self->body.position.coordinates, &self->body.rotation, self->body.velocity.x,
                                      self->body.velocity.y, self->body.velocity.z);
        if (Pl00R01TestEntityMapCollision(self) < 0) {
            Pl00R01MoveEntityWithMapCollision(self);
        } else {
            position.x = self->body.position.components.x.parts.units;
            position.y = self->body.position.components.y.parts.units;
            position.z = self->body.position.components.z.parts.units;
            Pl00R01AddHitSphere(&position, &self->hit, ((uint32_t)self->body.index << 24) | 0x208008, 0x40fff);
            self->hit = 0;
            self->body.airborne = 1;
            self->body.onEntity = 0;
            self->body.groundEntity = 0;
            self->hitX = self->body.previousPosition.x.parts.units;
            self->hitZ = self->body.previousPosition.z.parts.units;
            return;
        }
    }
    self->body.state++;
}

/* 0x8010D4D8 */
void UnusedThrownShot_ReplaceWithStageObject(UnusedThrownShot *self)
{
    EntityBody *next;

    next = Pl00R01CreateStageObject();
    if (next != 0) {
        next->flags = 1;
        next->type = 2;
        next->spawnFlags |= 1;
        next->position = self->body.position;
    }
    Pl00R01RemoveEffect(&self->body);
}

/* 0x8010D0D0 */
void UnusedThrownShot_Launch(UnusedThrownShot *self)
{
    Pl00R01Player *player = &g_pl00R01Player;
    int cost;

    self->body.flags |= 6;
    self->body.engineFlags |= ENGINE_DRAW | ENGINE_DRAW_MODEL | ENGINE_KEEP_ON_AREA_CHANGE;
    if (Pl00R01AttachEntityModelDefault(self) == 0) {
        Pl00R01RemoveEffect(&self->body);
        return;
    }
    self->hit = 0;
    self->body.spawn.settings.spawnSetting = Pl00R01GetWeaponRange(player, 1);
    self->body.spawn.settings.spawnSetting2 = Pl00R01GetWeaponAttack(player, 1);
    self->body.velocity.y = -256;
    self->body.velocity.x = 0;
    self->body.velocity.z = -1536;
    self->body.position.components.x.value = player->handPosition.x << 16;
    self->body.position.components.y.value = player->handPosition.y << 16;
    self->body.position.components.z.value = player->handPosition.z << 16;
    self->body.rotation.pitch = player->rotation.pitch;
    self->body.rotation.heading = player->rotation.heading;
    self->body.rotation.roll = 0;
    Pl00R01MovePositionByRotation(&self->body.previousPosition, &self->body.rotation, 0, 0, -self->body.velocity.z * 2);
    self->body.collisionShape = &g_unusedThrownShotCollisionShape;
    self->body.airborne = 0;
    self->body.onEntity = 0;
    self->body.extraCollisionShapes = g_unusedThrownShotExtraCollisionShapes;
    self->body.entityCollision = 0;
    Pl00R01MoveEntityWithMapCollision(self);
    Pl00R01PlaySoundAt(SOUND_BODY_THUD, &self->body.position);
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    self->body.state = 3;
}
