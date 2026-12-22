#include "angles.h"
#include "bonne_drache_hover.h"
#include "bonne_drache_line.h"
#include "bonne_drache_pokte_states.h"
#include "bonne_drache_turns.h"
#include "collision_functions.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"

CollisionShape g_bonneDrachePokteCollisionShape = { -256, 256, -256, 256, -256, 256 };

/* 0x800FB44C */
CollisionShape g_bonneDracheCollisionShape = { -160, 160, -160, 160, -160, 160 };

/* 0x800EF2EC */
void BonneDrache_SpawnAttachedRisingSmoke(Model *parent)
{
    Model *smoke = CreateStageModel();
    if (smoke) {
        smoke->flags = 1;
        smoke->spawnFlags |= 2;
        smoke->type = 3;
        smoke->variant = 0x1b;
        smoke->statsRow = 0;
        smoke->position.components.x.parts.units = parent->position.components.x.parts.units;
        smoke->position.components.y.parts.units = parent->position.components.y.parts.units;
        smoke->position.components.z.parts.units = parent->position.components.z.parts.units;
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.values.spawnValue2 = 60;
        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)parent;
    }
}

/* 0x800F1E70 */
int ApproachVerticalSpeed(Model *entity, int maxSpeed)
{
    short speed;
    int oldSpeed;
    int newSpeed;
    speed = entity->velocity.y;
    oldSpeed = speed;
    if (maxSpeed >= abs(oldSpeed)) {
        entity->velocity.y = speed + entity->acceleration.y;
        if (maxSpeed <= abs(entity->velocity.y)) {
            return 1;
        }
    } else {
        entity->velocity.y = speed - entity->acceleration.y;
        newSpeed = entity->velocity.y;
        if (maxSpeed >= abs(newSpeed) || (oldSpeed ^ newSpeed) < 0) {
            return -1;
        }
    }
    return 0;
}

/* 0x800F1B98 */
uint8_t *BonneDrache_FireStraightBulletAtPlayer(Model *self, int side, int maxAim)
{
    SceneObject *shot;
    EntityPosition *pos;
    int headingDelta;
    int pitchDelta;
    LongVector muzzle;
    EntityRotation angles;
    EntityPosition aimPoint;
    angles.pitch = self->rotation.pitch;
    angles.heading = self->rotation.heading;
    angles.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 1024 : -1024, 3712, -4992);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if ((self->variant & 0xf) < 2) {
            shot->variant = 0;
        } else {
            shot->variant = 4;
        }
        shot->spawnFlags |= 2;
        pos = (EntityPosition *)&shot->position;
        pos->x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value + muzzle.y;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        aimPoint = g_playerEntity.position.coordinates;
        aimPoint.y.parts.units -= 64;
        headingDelta = GetHeadingTo(&g_playerEntity.position.coordinates, pos);
        headingDelta = ShortestAngleDelta12(self->rotation.heading, headingDelta);
        if (headingDelta > maxAim) {
            headingDelta = maxAim;
        }
        if (headingDelta < -maxAim) {
            headingDelta = -maxAim;
        }
        pitchDelta = ANGLE_180 - GetPitchTo(&aimPoint, pos);
        pitchDelta = ShortestAngleDelta12(self->rotation.pitch, pitchDelta);
        if (pitchDelta > maxAim) {
            pitchDelta = maxAim;
        }
        if (pitchDelta < -maxAim) {
            pitchDelta = -maxAim;
        }
        shot->rotation.pitch = pitchDelta + self->rotation.pitch;
        shot->rotation.heading = self->rotation.heading + headingDelta;
        shot->rotation.roll = self->rotation.roll;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[self->type][self->variant & 0xf].attackDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800F1284 */
void BonneDrache_TurnTowardHeading(Model *self)
{
    int delta;
    int target;
    short speed;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    target = (signed char)data->climb * 4;
    delta = ShortestAngleDelta12(self->rotation.pitch, target);
    if ((uint32_t)(delta + 8) < 16) {
        self->rotation.pitch = target;
    } else {
        self->rotation.pitch += (delta > 0) ? 8 : -8;
    }
    if ((data->statusData.bytes.status & BONNE_DRACHE_NO_BANKING) == 0) {
        delta = ShortestAngleDelta12(self->rotation.heading, self->previousRotation.heading);
        speed = self->velocity.z;
        if (speed != 0) {
            self->travelHeadingData.turnStep = delta * (abs(speed >> 6) + 2);
        } else {
            self->travelHeadingData.turnStep = delta * 2;
        }
        target = self->travelHeadingData.turnStep;
        delta = ShortestAngleDelta12(self->rotation.roll, target);
        if ((uint32_t)(delta + 8) < 16) {
            self->rotation.roll = target;
            return;
        }
        self->rotation.roll += (delta > 0) ? 8 : -8;
    }
}

/* 0x800EF8A0 */
void BonneDrache_Pokte_Init(Model *self, BonneDracheData *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->collisionShape = &g_bonneDrachePokteCollisionShape;
    self->airborne = 1;
    ENTITY_START_STATE(self, 1);
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->velocity.y = 256 - (signed char)self->spawn.settings.spawnSetting4;
    data->work.hover.baseHeight = GetEntityFloorHeight((EntityBody *)self) - 314;
    data->work.hover.topHeight = data->work.hover.baseHeight - 320;
    BonneDrache_Pokte_RunAction(self, data, scene);
}

/* 0x800EFC24 */
void BonneDrache_SaulKada_HoverAbovePlayer(Model *self)
{
    int heightError;
    int homeLimit;
    int playerLimit;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    if ((data->flags & 4) == 0) {
        if ((data->flags & 3) == 0) {
            BonneDrache_OscillateVerticalSpeed(self);
        }
        playerLimit = player->position.components.y.parts.units - 600;
        homeLimit = self->moveHeading - 400;
        if (playerLimit < homeLimit) {
            heightError = self->position.components.y.parts.units - playerLimit;
        } else {
            heightError = self->position.components.y.parts.units - homeLimit;
        }
        if (heightError > 200) {
            self->acceleration.y = -16;
            data->flags |= 4;
        }
        if (heightError < -200) {
            self->acceleration.y = 16;
            data->flags |= 4;
            return;
        }
    } else {
        heightError = BonneDrache_OscillateNearPlayerHeight(self, 512);
        if (heightError != 0) {
            data->climb = 48;
            data->flags &= ~4;
            if (self->acceleration.y > 0) {
                self->acceleration.y = -8;
            } else {
                self->acceleration.y = 8;
            }
        }
    }
}

/* 0x800F1F10 */
int BonneDrache_SaulKada_CollideWithMap(Model *self)
{
    uint32_t result;
    int flags;
    int zone;
    int floorHeight;
    EntityPosition aheadSpot;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int lookDistance;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    flags = 0;
    result = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    if (result & COLLISION_OFF_MAP) {
        data->statusData.bytes.moveFlags |= BONNE_DRACHE_OFF_MAP;
    }
    if ((int)result < 0) {
        flags = 8;
        if ((data->flags & BONNE_DRACHE_NO_WALL_COLLISION) == 0 &&
            (ResolveEntityMapCollision((EntityBody *)self, 2) & COLLISION_WALL) != 0) {
            flags = 9;
        }
    } else {
        zone = FindAreaZone(&self->position);
        if (zone != 0 && (CollideEntityWithAreaZone((EntityBody *)self, zone) & COLLISION_WALL) != 0) {
            flags = 1;
        }
    }
    self->moveHeading = GetEntityFloorHeight((EntityBody *)self);
    if (data->statusData.bytes.status & BONNE_DRACHE_LOOK_AHEAD) {
        lookDistance = ComputeFixedPointProjectionTerm(self->velocity.z, -self->acceleration.z);
        lookDistance = (lookDistance >> 16) + 640;
        if (BonneDrache_TestLineAhead(self, lookDistance, &self->rotation, &aheadSpot) < 0) {
            if (self->acceleration.y > 0) {
                flags |= 4;
            }
            floorHeight = FindFloorHeightAt(&aheadSpot, &g_bonneDracheCollisionShape, 0, 0xff);
            if (self->moveHeading - 400 > floorHeight) {
                flags |= 2;
                if (data->statusData.bytes.status & BONNE_DRACHE_SAVE_BLOCKED_SPOT) {
                    self->spawn.settings.spawnSetting3 = (uint8_t)(aheadSpot.x.parts.units >> 9);
                    self->spawn.settings.spawnSetting4 = (uint8_t)(aheadSpot.z.parts.units >> 9);
                }
            }
        } else if (FindAreaZone(&aheadSpot) != 0) {
            flags |= 2;
            if (data->statusData.bytes.status & BONNE_DRACHE_SAVE_BLOCKED_SPOT) {
                self->spawn.settings.spawnSetting3 = (uint8_t)(aheadSpot.x.parts.units >> 9);
                self->spawn.settings.spawnSetting4 = (uint8_t)(aheadSpot.z.parts.units >> 9);
            }
        }
    }
    data->statusData.bytes.moveFlags = (uint8_t)flags;
    return 0;
}

/* 0x800F1DCC */
int BonneDrache_TakeDamage(Model *self)
{
    int result;
    uint32_t damage;
    result = 0;
    damage = BONNE_DRACHE_DATA(self)->work.collision.flags & HIT_DAMAGE;
    if (damage != 0 && (BONNE_DRACHE_DATA(self)->work.collision.flags & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((int)damage >= (short)self->maxLife >> 2) {
            result = 1;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
        }
    }
    return result;
}
