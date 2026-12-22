#include "angles.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_views.h"
#include "event_scene.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "kimotoma_truck_effects.h"
#include "kimotoma_truck_ride.h"
#include "kimotoma_truck_scene.h"
#include "kimotoma_truck_update.h"
#include "machine_functions.h"
#include "message_ids.h"
#include "models_misc.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "sera_particle_work.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "world_functions.h"

/* 0x800F5060 */
void KimotomaTruck_IdleEngine(Model *self, EventScene *scene)
{
    if (scene->cueTime & 1) {
        self->scale.z = 513;
        self->scale.y = 513;
        self->scale.x = 513;
    } else {
        self->scale.z = 512;
        self->scale.y = 512;
        self->scale.x = 512;
    }
    if (scene->cue == 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->scale.z = 512;
        self->scale.y = 512;
        self->scale.x = 512;
    }
}

/* 0x800F50B0 */
void KimotomaTruck_SpinAndSpeedOff(Model *self, EventScene *scene)
{
    switch (self->phase) {
        case 0:
            self->rotation.heading &= ANGLE_MASK;
            self->velocity.z = 0;
            self->phase++;
        case 1:
            self->velocity.z -= 16;
            if (self->velocity.z < -384) {
                self->velocity.z = -384;
            }
            self->rotation.heading += 20;
            if (self->rotation.heading >= ANGLE_360) {
                self->rotation.heading = 0;
                self->phase++;
            }
            if ((g_frameCounter & 3) == 0) {
                KimotomaTruck_SpawnDustAtSpot(self, 2, 64);
                KimotomaTruck_SpawnDustAtSpot(self, 3, 64);
            }
            break;
        case 2:
            self->velocity.z -= 32;
            if (self->velocity.z < -768) {
                self->velocity.z = -768;
            }
            if ((g_frameCounter & 3) == 0) {
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 0, 192);
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
                KimotomaTruck_SpawnDustAtSpot(self, 2, 64);
                KimotomaTruck_SpawnDustAtSpot(self, 3, 64);
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (scene->cue == 2) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
}

/* 0x800F4F34 */
void KimotomaTruck_Init(Model *self)
{
    uint16_t floorHeight;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->life = 1;
    self->maxLife = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->collisionShape = &g_kimotomaTruckCollisionShape;
    if (self->variant == 0) {
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapes = &g_kimotomaTruckExtraCollisionShape;
        self->extraCollisionShapeCount = 1;
    }
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F5264 */
void KimotomaTruck_SkidOnTwoWheels(Model *self, EventScene *scene)
{
    switch (self->phase) {
        case 0:
            FIObjectPlaced(self); /* frame interpolation */
            self->position.components.x.value = 0x9000000;
            self->position.components.z.value = -0x6000000;
            self->rotation.heading = ANGLE_45;
            self->rotation.roll = 256;
            self->pitchSpeed = 0;
            self->turnSpeed = 32;
            self->phase++;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, 0, 0, 0, self->velocity.z);
            self->rotation.heading += self->turnSpeed;
            if (self->rotation.heading > ANGLE_90) {
                self->phase++;
            }
            if ((g_frameCounter & 3) == 0) {
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 3, 192);
            }
            break;
        case 2:
            self->velocity.z += 48;
            if (self->velocity.z >= 0) {
                self->velocity.z = 0;
                self->phase++;
            }
            self->turnSpeed -= 2;
            if (self->turnSpeed < 0) {
                self->turnSpeed = 0;
            }
            self->rotation.heading += self->turnSpeed;
            MovePositionAtHeading(&self->position.coordinates, 0, 0, 0, self->velocity.z);
            if ((g_frameCounter & 3) == 0) {
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 3, 192);
            }
            break;
        case 3:
            self->velocity.z -= 64;
            if (self->velocity.z < -1024) {
                self->velocity.z = -1024;
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            self->rotation.heading -= 16;
            if (self->rotation.heading < ANGLE_90) {
                self->rotation.heading = ANGLE_90;
            }
            self->pitchSpeed += 4;
            self->rotation.roll -= self->pitchSpeed;
            if (self->rotation.roll < 0) {
                self->rotation.roll = 0;
            }
            if ((g_frameCounter & 3) == 0) {
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 0, 192);
                KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
                KimotomaTruck_SpawnDustAtSpot(self, 2, 64);
                KimotomaTruck_SpawnDustAtSpot(self, 3, 64);
            }
    }
    self->position.components.y.parts.units = rcossin_tbl[(self->rotation.roll & ANGLE_MASK) * 2] * -104 >> 12;
    if (scene->cue == 3) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
}

/* 0x800F5C6C */
void TalkToKimotomaTruck(Model *self)
{
    short position[3];
    switch (self->step) {
        case 0:
            if (IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
                /* The position is filled in, but the call below passes none. */
                position[0] = self->position.components.x.parts.units;
                position[1] = self->position.components.y.parts.units;
                position[2] = self->position.components.z.parts.units;
                BeginDialogueAtPosition(0, 0, 0x12, 0, MESSAGE_KIMOTOMA_E_TRUCK_STILL_RUNS);
                self->step = 1;
            }
            break;
        case 1:
            if (g_dialogueEvent.active == 0) {
                self->step = 0;
            }
            break;
    }
}

/* 0x800F5A38 */
void AttachPlayerToKimotomaTruck(Model *self, int seatX, int seatY, int seatZ)
{
    LongVector seat;
    Player *player;
    seat = RotateVectorYXZ(&self->rotation, seatX, seatY, seatZ);
    player = &g_player;
    player->position.components.x.value = self->position.components.x.value + seat.x;
    player->position.components.y.value = self->position.components.y.value + seat.y;
    player->position.components.z.value = self->position.components.z.value + seat.z;
    player->rotation.heading = self->rotation.heading;
}

/* 0x800F5564 */
void KimotomaTruck_DriveOnFloor(Model *self, EventScene *scene)
{
    if (self->phase == 0) {
        self->position.components.x.value = 0x06000000;
        self->position.components.y.parts.units = GetEntityFloorHeight(self);
        self->phase++;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -768);
    if (scene->cue == 4) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
}

/* 0x800F4FE0 */
void KimotomaTruck_RunVariant(Model *self)
{
    if (self->variant == 0) {
        KimotomaTruck_RunState(self);
    } else {
        TalkToKimotomaTruck(self);
    }
}

/* 0x800F5020 */
void KimotomaTruck_RunState(Model *self)
{
    g_kimotomaTruckSteps[self->step](self, (EventScene *)&g_eventSceneFlags);
}

/* 0x800F4E68 */
void UpdateKimotomaTruck(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_kimotomaTruckStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        QueueCollisionProbe(self, 1, -1, 0);
        AddShadow((struct EntityBody *)self, 256, 128, 1);
    }
}

CollisionShape g_kimotomaTruckCollisionShape = { -32, 32, -32, 32, -32, 32 };

CollisionCylinder g_kimotomaTruckExtraCollisionShape = { 128, 0, 0, 256, -128, 128 };

/* 0x800F5824 */
void KimotomaTruck_Explode(Model *self)
{
    int16_t *blast;
    Model *spawned;
    unsigned int count;
    switch (self->phase) {
        case 0:
            blast = g_kimotomaTruckBlasts[0];
            count = 3;
            do {
                spawned = CreateCommonModel();
                if (spawned) {
                    spawned->flags = 1;
                    spawned->type = 7;
                    spawned->subtype = 0;
                    spawned->variant = 0x10;
                    spawned->spawnFlags |= 2;
                    spawned->position.components.x.parts.units = self->position.components.x.parts.units + blast[0];
                    spawned->position.components.y.parts.units = self->position.components.y.parts.units + blast[1];
                    spawned->position.components.z.parts.units = self->position.components.z.parts.units + blast[2];
                    spawned->spawn.values.spawnValue = blast[3];
                    spawned->spawn.values.spawnValue2 = 0;
                }
                blast += 4;
            } while (count-- > 0);
            blast = g_kimotomaTruckBlastMotions[0];
            count = 5;
            do {
                spawned = CreateStageModel();
                if (spawned) {
                    spawned->flags = 1;
                    spawned->type = 0x26;
                    spawned->subtype = 0;
                    spawned->variant = 2;
                    spawned->spawnFlags |= 2;
                    spawned->position.coordinates = self->position.coordinates;
                    *(ArcVelocity *)&spawned->velocity = *(ArcVelocity *)blast;
                    spawned->rotation.heading = blast[3];
                    spawned->travelHeadingData.timer = 60;
                    spawned->spawn.spawnSettings = 0;
                }
                blast += 4;
            } while (count-- > 0);
            self->velocity.y = -2048;
            self->velocity.z = 0;
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 192);
            RemoveModel(self);
            break;
        case 1:
            self->rotation.pitch += 128;
            self->rotation.heading += 128;
            self->position.components.y.value += (uint32_t)self->velocity.y << 12;
            self->position.components.x.value += 0x400000;
            self->velocity.y += 64;
            break;
    }
}

/* 0x800F55FC */
void KimotomaTruck_DriveBackAcross(Model *self, EventScene *scene)
{
    if (self->phase == 0) {
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.value = -0x7000000;
        self->position.components.z.value = -0xc000000;
        self->rotation.heading = ANGLE_180;
        self->phase++;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -768);
    AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
    if (scene->cue == 5) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    if ((g_frameCounter & 3) == 0) {
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 0, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 2, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 3, 192);
    }
}

/* 0x800F56F4 */
void KimotomaTruck_DriveAndShiftPlayer(Model *self, EventScene *scene)
{
    int cueTime;
    int16_t *ridePosition;
    if (self->phase == 0) {
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.z.value = -0x2000000;
        self->phase++;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -768);
    cueTime = scene->cueTime;
    if (cueTime < 10) {
        AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
    } else if (cueTime <= 23) {
        ridePosition = g_kimotomaTruckRidePositions[cueTime - 10];
        AttachPlayerToKimotomaTruck(self, -ridePosition[0], -1792, ridePosition[1] - 896);
    }
    if ((g_frameCounter & 3) == 0) {
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 0, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
        KimotomaTruck_SpawnDustAtSpot(self, 2, 64);
        KimotomaTruck_SpawnDustAtSpot(self, 3, 64);
    }
    if (self->position.components.z.parts.units > 3072) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F5AC4 */
void KimotomaTruck_SpawnAnimatedSpriteAtSpot(Model *self, int spotIndex, uint16_t heading)
{
    LongVector rotatedSpot;
    Unit *puff;
    EffectSpawnSpot *spot;
    spot = &g_kimotomaTruckEffectSpots[spotIndex];
    rotatedSpot = RotateVectorYXZ(&self->rotation, spot->x << 4, spot->y << 4, spot->z << 4);
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->variant = 3;
        puff->spawnFlags |= 2;
        puff->position.x = (short)(rotatedSpot.x >> 16) + self->position.components.x.parts.units;
        puff->position.y = (short)(rotatedSpot.y >> 16) + self->position.components.y.parts.units;
        puff->position.z = (short)(rotatedSpot.z >> 16) + self->position.components.z.parts.units;
        puff->spawn.values.spawnValue = heading;
    }
}

EffectSpawnSpot g_kimotomaTruckEffectSpots[4] = {
    { -100, -16, -220, 0 },
    { 100, -16, -220, 0 },
    { -100, -16, 200, 0 },
    { 100, -16, 200, 0 },
};

/* 0x800EE0D8 */
PaddedShortVector GetExtendedPartsMidpoint(void *model, SeraParticleWork *data)
{
    PaddedShortVector midpoint;
    PartPosition *inner;
    PartPosition *outer;
    ShortVector secondTip;
    inner = GetModelPartPosition(data->owner, 3);
    outer = GetModelPartPosition(data->owner, 4);
    midpoint.x = outer->x - (inner->x - outer->x);
    midpoint.y = outer->y - (inner->y - outer->y);
    midpoint.z = outer->z - (inner->z - outer->z);
    inner = GetModelPartPosition(data->owner, 6);
    outer = GetModelPartPosition(data->owner, 7);
    secondTip.x = outer->x - (inner->x - outer->x);
    secondTip.y = outer->y - (inner->y - outer->y);
    secondTip.z = outer->z - (inner->z - outer->z);
    midpoint.x = (midpoint.x + secondTip.x) >> 1;
    midpoint.y = (midpoint.y + secondTip.y) >> 1;
    midpoint.z = (midpoint.z + secondTip.z) >> 1;
    return midpoint;
}
