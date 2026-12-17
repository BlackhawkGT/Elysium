#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_tables.h"
#include "map_piece.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_units.h"
#include "entity_variant_dispatch.h"
#include "player_struct.h"
#include "world_functions.h"
#include "entity_helpers.h"
#include "scene_entity_functions.h"
#include "position_math_functions.h"
#include "entity_allocators.h"
#include "sound_names.h"

/* 0x800F93F4 */
void DrillBonLaunchedArm_TakeHitsWhileLiftable(SceneObject *self)
{
    DrillBonLaunchedArmData *data;
    EntityBody *owner;
    int destroyed;
    uint32_t lifted;
    ShortVector hitCenter;
    data = (DrillBonLaunchedArmData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    data->hitFlags = 0;
    self->tint = ENTITY_TINT_NORMAL;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        destroyed = AddEntityLife(self, -(data->hit.flags & HIT_DAMAGE));
        if (destroyed != 0) {
            self->step = 2;
            owner = data->owner;
            if (owner->type == 0x48 && *(signed char *)&owner->flags != 0) {
                owner->moveHeading = 0;
            }
        }
    } else {
        if ((data->flags & 1) == 0) {
            lifted = TryPlayerLiftEntity(self, 0);
            if (lifted != 0) {
                data->flags |= 1;
                self->step = 1;
            }
        }
    }
    g_drillBonLaunchedArmSaulKadaRuinsSteps[self->step](self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    hitCenter.x = self->position.coordinates.x.parts.units;
    hitCenter.y = self->position.coordinates.y.parts.units;
    hitCenter.z = self->position.coordinates.z.parts.units;
    if ((data->flags & 1) == 0) {
        AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400007,
                     (int)self->moveHeading | HIT_BODY);
        return;
    }
    AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200014),
                 (HIT_FROM_PLAYER | 8));
}

/* 0x800F99EC */
void DrillBonLaunchedArm_TakeHits(SceneObject *self)
{
    DrillBonLaunchedArmData *data = (DrillBonLaunchedArmData *)&self->data;
    int destroyed;
    ShortVector hitCenter;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    data->hitFlags = 0;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        destroyed = AddEntityLife(self, -(int)(data->hit.flags & HIT_DAMAGE));
        if (destroyed != 0) {
            self->step = 1;
        }
    }
    g_drillBonLaunchedArmVariant1Steps[self->step](self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units;
    hitCenter.z = self->position.components.z.parts.units;
    AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400007,
                 (int)self->moveHeading | (HIT_BODY | HIT_ELECTRIC));
}

/* 0x800FA1F8 */
void SpawnDrillBonLaunchedArmWithSound(Actor *owner, short *pos, EntityRotation *rot, uint8_t mode)
{
    SceneObject *missile;
    SceneObject *sidePiece;
    signed char i;
    DrillBonLaunchedArmData *data;

    missile = CreateStageObject();
    if (missile != 0) {
        data = DRILL_BON_LAUNCHED_ARM_DATA(missile);
        missile->flags = 1;
        missile->type = 0x17;
        missile->spawnFlags |= 2;
        missile->position.components.x.value = (uint32_t)pos[0] << 16;
        missile->position.components.y.value = (uint32_t)pos[1] << 16;
        missile->position.components.z.value = (uint32_t)pos[2] << 16;
        missile->rotation.pitch = rot->pitch;
        missile->rotation.heading = rot->heading;
        missile->rotation.roll = rot->roll;
        missile->moveHeading = g_entityStats[owner->type][owner->variant].attackDamage;
        missile->variant = mode;
        if (mode) {
            for (i = 0; i < 2; i++) {
                sidePiece = CreateStageObject();
                if (sidePiece != 0) {
                    sidePiece->flags = 1;
                    sidePiece->type = 0x17;
                    sidePiece->variant = 2;
                    sidePiece->spawnFlags |= 2;
                    sidePiece->position.components.x.value = (uint32_t)pos[0] << 16;
                    sidePiece->position.components.y.value = (uint32_t)pos[1] << 16;
                    sidePiece->position.components.z.value = (uint32_t)pos[2] << 16;
                    sidePiece->rotation.pitch = rot->pitch;
                    sidePiece->rotation.heading = rot->heading;
                    sidePiece->rotation.roll = rot->roll;
                    sidePiece->moveHeading = g_entityStats[owner->type][owner->variant].attackDamage;
                    data->sidePieces[i] = sidePiece;
                }
            }
            PlaySoundAt(SOUND_DRILL_BON_ARM_LAUNCH_WITH_SIDE_PIECES, &missile->position.coordinates);
        } else {
            PlaySoundAt(SOUND_DRILL_BON_ARM_LAUNCH, &missile->position.coordinates);
        }
        data->owner = (EntityBody *)owner;
        data->hitCooldown = 9;
    }
}

/* 0x800F9DE4 */
void UpdateDrillBonChasingBomb_Variant2(SceneObject *self)
{
    if (!self->state) {
        if (AttachEntityModelDefault(self)) {
            self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
            ++self->state;
            return;
        }
    } else if (self->state != 2)
        return;
    RemoveObject(self);
}

/* 0x800F97DC */
void DrillBonLaunchedArm_SaulKadaRuins_MoveUntilBlocked(SceneObject *self)
{
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    DrillBonLaunchedArm_MoveWithCollision(self);
    if (data->hitFlags & 5)
        self->step = 2;
}

/* 0x800F96D4 */
void DrillBonLaunchedArm_SaulKadaRuins_RunLiftedStep(SceneObject *self)
{
    g_drillBonLaunchedArmSaulKadaRuinsLiftedSteps[self->phase](self);
}

/* 0x800F9340 */
void DrillBonLaunchedArm_SaulKadaRuins_Init(SceneObject *self)
{
    int attached;
    DrillBonLaunchedArmData *data = (DrillBonLaunchedArmData *)&self->data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveObject(self);
        return;
    }
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->airborne = 1;
    self->collisionShape = &g_drillBonLaunchedArmCollisionShape;
    self->extraCollisionShapes = g_drillBonLaunchedArmExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->velocity.z = -1024;
    self->maxLife = 80;
    self->life = 80;
    self->state++;
    data->unusedStartupByte = 0;
    data->flags = 2;
    data->timer = 200;
    data->hit.flags = 0;
    DrillBonLaunchedArm_TakeHitsWhileLiftable(self);
}

/* 0x800F9960 */
void DrillBonLaunchedArm_Variant1_Init(SceneObject *self)
{
    DrillBonLaunchedArmData *data = (DrillBonLaunchedArmData *)&self->data;
    self->airborne = 1;
    self->collisionShape = &g_drillBonLaunchedArmCollisionShape;
    self->extraCollisionShapes = g_drillBonLaunchedArmExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->velocity.z = -1024;
    self->maxLife = 80;
    self->life = 80;
    self->state++;
    data->unusedStartupByte = 0;
    data->flags = 2;
    data->timer = 200;
    data->hit.flags = 0;
    DrillBonLaunchedArm_TakeHits(self);
    SpawnDrillBonBombTether(self);
}

/* 0x800F984C */
void DrillBonLaunchedArm_SaulKadaRuins_SpawnEffectAndEnd(SceneObject *self)
{
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    EntityBody *owner;
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position.components.x.parts.units = self->position.components.x.parts.units;
        explosion->position.components.y.parts.units = self->position.components.y.parts.units;
        explosion->position.components.z.parts.units = self->position.components.z.parts.units;
        explosion->spawn.values.spawnValue = 128;
        explosion->spawn.values.spawnValue2 = 0;
    }
    self->state = 2;
    owner = data->owner;
    if (owner->type == 0x48 && (signed char)owner->flags != 0) {
        owner->moveHeading = 0;
    }
}

/* 0x800F9D14 */
void DrillBonLaunchedArm_Explode(SceneObject *self)
{
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    EntityBody *owner;
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position.components.x.parts.units = self->position.components.x.parts.units;
        explosion->position.components.y.parts.units = self->position.components.y.parts.units;
        explosion->position.components.z.parts.units = self->position.components.z.parts.units;
        explosion->spawn.values.spawnValue = 128;
        explosion->spawn.values.spawnValue2 = 0;
    }
    self->state = 2;
    data->sidePieces[0]->state = 2;
    data->sidePieces[1]->state = 2;
    owner = data->owner;
    if (owner->type == 0x48 && (signed char)owner->flags != 0) {
        owner->moveHeading = 0;
    }
}

/* 0x800F9710 */
void DrillBonLaunchedArm_SaulKadaRuins_HeldByPlayer(SceneObject *self)
{
    uint32_t release;
    LongVector rotated;
    Player *player = &g_player;
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&rotated, 0, -512, -1024);
            self->velocity.x = 0;
            self->velocity.y = rotated.y;
            self->velocity.z = rotated.z;
        } else {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->phase++;
        DrillBonLaunchedArm_SaulKadaRuins_MoveUntilBlocked(self);
    }
}

/* 0x800F92C8 */
void UpdateDrillBonChasingBomb_SaulKadaRuins(SceneObject *self)
{
    ENTITY_HANDLER(self, g_drillBonLaunchedArmSaulKadaRuinsVariants, variant)(self);
}

/* 0x800F9904 */
void HomingSparkBall_Remove(SceneObject *self)
{
    RemoveObject(self);
}

/* 0x800FAF98 */
void HoverGustaffLockOn_Remove(SceneObject *self)
{
    RemoveObject(self);
}

/* 0x800F23C4 */
void NinoDefenseGunShell_RemoveAfterFlight(SceneObject *self)
{
    RemoveObject(self);
}

/* 0x800F23A4 */
void NinoDefenseGunShell_RemoveOnHit(SceneObject *self)
{
    RemoveObject(self);
}

/* 0x800FA0F8 */
uint32_t DrillBonLaunchedArm_MoveWithCollision(SceneObject *self)
{
    int value;
    uint32_t collision = 0;
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    value = TestEntityMapCollision((EntityBody *)self);
    if (value < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int32_t)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->hitFlags |= 1;
        }
    }
    value = GetEntityFloorHeight((EntityBody *)self);
    if ((data->flags & 2) == 0) {
        if ((int32_t)((uint32_t)value - (uint32_t)(int32_t)self->position.components.y.parts.units) > 32) {
            data->hitFlags |= 2;
            return collision;
        }
        self->position.components.y.parts.units = (short)value;
    } else if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)value;
        data->hitFlags |= 4;
    }
    return collision;
}

/* 0x800F9E50 */
void ChasePlayerWhenInView(SceneObject *self, EntityPosition *target, int unused)
{
    EntityPosition *position = &g_playerEntity.position.coordinates;
    uint16_t savedHeading;
    EntityPosition *selfPosition;
    uint32_t inView;
    short targetPitch;
    int distance;
    uint32_t heading;
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    inView = IsInFacingArc((struct EntityBody *)self, position, 32);
    if ((signed char)inView != 0) {
        distance = GetDistanceXZ(&g_playerEntity.position.coordinates, (position = &self->position.coordinates));
        if (distance > 512) {
            heading = GetHeadingTo(target, position);
            TurnEntityToward((struct EntityBody *)self, (short)heading, 32);
            self->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
            targetPitch = ANGLE_180 - GetPitchTo(target, position);
            if ((short)(targetPitch - self->rotation.pitch) > 0) {
                self->rotation.pitch += 16;
            } else {
                self->rotation.pitch -= 16;
            }
            self->subPhase = 0;
            data->speed = 0;
            if (self->velocity.z < -1024) {
                self->velocity.z = -1024;
            } else {
                self->velocity.z -= 128;
            }
        }
    } else {
        if (self->subPhase == 0) {
            self->acceleration.z = 16;
            self->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
            self->subPhase++;
        }
        if (self->velocity.z > -512) {
            self->subPhase = 0;
        } else {
            self->velocity.z += self->acceleration.z;
        }
        selfPosition = &self->position.coordinates;
        {
            uint16_t swapHeading = self->rotation.heading;
            self->rotation.heading = self->spawn.values.spawnValue2;
            self->spawn.values.spawnValue2 = swapHeading;
        }
        heading = GetHeadingTo(target, selfPosition);
        TurnEntityToward((struct EntityBody *)self, (short)heading, 32);
        savedHeading = *(uint16_t *)&self->rotation.heading;
        self->rotation.heading = *(uint16_t *)&self->spawn.values.spawnValue2;
        heading = GetHeadingTo(target, selfPosition);
        TurnEntityToward((struct EntityBody *)self, (short)heading, (*(uint16_t *)&data->speed >> 4) + 32);
        data->speed += 8;
        if (*(uint16_t *)&data->speed > 512) {
            data->speed = 512;
        }
        self->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
        self->rotation.heading = savedHeading;
        targetPitch = ANGLE_180 - GetPitchTo(target, selfPosition);
        if ((short)(targetPitch - self->rotation.pitch) > 0) {
            self->rotation.pitch += 16;
        } else {
            self->rotation.pitch -= 16;
        }
    }
    MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
    {
        uint16_t swapHeading = self->rotation.heading;
        self->rotation.heading = self->spawn.values.spawnValue2;
        self->spawn.values.spawnValue2 = swapHeading;
    }
}

/* 0x800F9B08 */
void DrillBonLaunchedArm_ChasePlayer(SceneObject *self)
{
    Player *player = &g_player;
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    EntityPosition target;
    uint16_t savedRoll;
    signed char i;
    int floorHeight;

    if (data->hitCooldown == 0) {
        PlaySoundAt(SOUND_DRILL_BON_ARM_CHASE, &self->position.coordinates);
        data->hitCooldown = 9;
    } else {
        --data->hitCooldown;
    }
    target.x.value = player->position.components.x.value;
    target.y.value = player->position.components.y.value - WORLD_UNITS(128);
    target.z.value = player->position.components.z.value;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    ChasePlayerWhenInView(self, &target, 0);
    self->rotation.roll = (self->rotation.roll + 256) & ANGLE_MASK;
    if (MoveEntityWithMapCollision((EntityBody *)self) & COLLISION_WALL) {
        self->step = 1;
    } else {
        floorHeight = GetEntityFloorHeight((EntityBody *)self);
        if (floorHeight - 64 < self->position.components.y.parts.units) {
            self->position.components.y.parts.units = floorHeight - 64;
        }
    }
    if (data->timer != 0) {
        --data->timer;
    } else {
        self->step = 1;
        data->sidePieces[0]->state = 2;
        data->sidePieces[1]->state = 2;
    }
    for (i = 0; i < 2; ++i) {
        data->sidePieces[i]->rotation.heading = self->rotation.heading;
        data->sidePieces[i]->rotation.pitch = self->rotation.pitch;
        savedRoll = data->sidePieces[i]->rotation.roll;
        data->sidePieces[i]->rotation.roll = self->rotation.roll;
        data->sidePieces[i]->position.coordinates = self->position.coordinates;
        if (i) {
            MovePositionByRotation(&data->sidePieces[i]->position.coordinates, &data->sidePieces[i]->rotation, 0, 1024,
                                   0);
        } else {
            MovePositionByRotation(&data->sidePieces[0]->position.coordinates, &data->sidePieces[0]->rotation, 0, -1024,
                                   0);
        }
        data->sidePieces[i]->rotation.roll = savedRoll;
    }
}

/* 0x800F95D0 */
void DrillBonLaunchedArm_SaulKadaRuins_ChasePlayer(SceneObject *self)
{
    DrillBonLaunchedArmData *data = DRILL_BON_LAUNCHED_ARM_DATA(self);
    EntityPosition target;
    int floorHeight;

    target.x.value = g_playerEntity.position.components.x.value;
    target.y.value = g_playerEntity.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_playerEntity.position.components.z.value;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    ChasePlayerWhenInView(self, &target, 0);
    self->rotation.roll = (self->rotation.roll + 256) & ANGLE_MASK;
    if (MoveEntityWithMapCollision((EntityBody *)self) & COLLISION_WALL) {
        self->step = 2;
    } else {
        floorHeight = GetEntityFloorHeight((EntityBody *)self);
        if (floorHeight - 64 < self->position.components.y.parts.units) {
            self->position.components.y.parts.units = floorHeight - 64;
        }
    }
    if (data->timer != 0) {
        --data->timer;
    } else {
        self->step = 2;
    }
}

extern SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsStates[];

/* 0x800F9304 */
void DrillBonLaunchedArm_SaulKadaRuins_RunStates(SceneObject *self)
{
    ENTITY_HANDLER(self, g_drillBonLaunchedArmSaulKadaRuinsStates, state)(self);
}

extern SceneObjectFunc g_drillBonLaunchedArmVariant1States[];

/* 0x800F9924 */
void UpdateDrillBonChasingBomb_Variant1(SceneObject *self)
{
    ENTITY_HANDLER(self, g_drillBonLaunchedArmVariant1States, state)(self);
}
