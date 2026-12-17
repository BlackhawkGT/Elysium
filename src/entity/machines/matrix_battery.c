#include "frame_counter.h"
#include "ps1_libgte.h"
#include "matrix_battery_states.h"
#include "angles.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "mirumijee_matrix_battery.h"
#include "matrix_battery_motion.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "actor_motion_views.h"
#include "actor_state_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_hit_views.h"
#include "entity_views.h"
#include "struct_copies.h"
#include "pose.h"
#include "player_struct.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EBF8C */
int MatrixBattery_TurnToTargetWithSound(Actor *self)
{
    int done;
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    switch ((uint8_t)data->pitchState) {
        case 0:
            data->pitchSoundTimer = 0;
            break;
        case 1:
            done = MatrixBattery_StepAngleToward(self, data, data->goalPitch);
            if (done != 0) {
                data->pitchState = 0;
                data->barrelPitch = data->goalPitch;
                break;
            }
            if (data->pitchSoundTimer == 0) {
                PlaySoundAt(SOUND_MATRIX_BATTERY_TILT, &self->position.coordinates);
                data->pitchSoundTimer = 20;
                break;
            }
            data->pitchSoundTimer--;
            break;
    }
    return (uint8_t)data->pitchState;
}

/* 0x800EC02C */
int MatrixBattery_AccelerateTurn(Actor *self, MatrixBatteryData *data, uint32_t targetHeading)
{
    int delta;
    data->turretTurn += self->turnSpeed >> 4;
    self->turnSpeed += self->turnAcceleration;
    if (self->turnSpeed > 96) {
        self->turnSpeed = 96;
    }
    if (self->turnSpeed < -96) {
        self->turnSpeed = -96;
    }
    delta = ShortestAngleDelta12(self->rotation.heading + data->turretTurn, targetHeading);
    if (((uint16_t)delta ^ self->turnAcceleration) & 0x8000) {
        return -1;
    }
    return 0;
}

/* 0x800EC318 */
int MatrixBattery_FireShell(Actor *self, EntityPosition *muzzle, ShortVector *velocity, int kind)
{
    SceneObject *shell;
    shell = CreateStageObject();
    if (shell != 0) {
        shell->flags = 1;
        shell->type = 8;
        shell->variant = kind;
        shell->position.coordinates = *muzzle;
        shell->velocity.x = 0;
        shell->velocity.y = velocity->y;
        shell->velocity.z = -velocity->z;
        shell->rotation.pitch = MATRIX_BATTERY_DATA(self)->barrelPitch;
        shell->rotation.heading = self->rotation.heading + MATRIX_BATTERY_DATA(self)->turretTurn;
        shell->rotation.roll = 0;
        StartCameraShakeAt(5120, 1024, 128, 4096, &self->position.coordinates);
    }
    return 0;
}

/* 0x800EB284 */
void MatrixBattery_Init(Actor *self)
{
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    EntityStats *stats;
    int life;
    int floorHeight;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life << 2;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_matrixBatteryCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->barrelPitch = -256;
    data->turretTurn = -768;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 2, MATRIX_BATTERY_GAUGE_COLOR);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EC124 */
int MatrixBattery_StepAngleToward(Actor *self, MatrixBatteryData *data, uint32_t targetPitch)
{
    int delta;
    delta = ShortestAngleDelta12(data->barrelPitch, targetPitch);
    if (delta > 0) {
        self->pitchSpeed = 96;
    }
    if (delta < 0) {
        self->pitchSpeed = -96;
    }
    data->barrelPitch += self->pitchSpeed >> 4;
    delta = ShortestAngleDelta12(data->barrelPitch, targetPitch);
    if ((((uint16_t)self->pitchSpeed ^ (uint16_t)delta) & 0x8000) != 0) {
        return -1;
    }
    return 0;
}

/* 0x800EBDE4 */
int MatrixBattery_TurnTowardPlayerByMode(Actor *self)
{
    MatrixBatteryData *data;
    int headingToPlayer;
    Player *player;
    data = MATRIX_BATTERY_DATA(self);
    player = &g_player;
    switch ((uint8_t)data->turnState) {
        case 0:
            break;
        case 1:
            headingToPlayer =
                ShortestAngleDelta12(self->rotation.heading + data->turretTurn,
                                     GetHeadingTo(&player->position.coordinates, &self->position.coordinates));
            if ((uint32_t)(headingToPlayer + 32) <= 64) {
                data->turnState = 0;
            } else {
                int acceleration = 16;
                if (headingToPlayer <= 0) {
                    acceleration = -16;
                }
                self->turnAcceleration = acceleration;
                data->turnState = 2;
            }
            data->turnSoundTimer = 0;
            break;
        case 2:
            headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            MatrixBattery_AccelerateTurn(self, data, headingToPlayer);
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading + data->turretTurn, headingToPlayer) + 32) <=
                64) {
                data->goalHeading = headingToPlayer;
                data->turnState = 3;
            }
            if (data->turnSoundTimer == 0) {
                PlaySoundAt(SOUND_MATRIX_BATTERY_TURN, &self->position.coordinates);
                data->turnSoundTimer = 20;
            } else {
                data->turnSoundTimer--;
            }
            break;
        case 3:
            if (MatrixBattery_DecelerateTurn(self, data) != 0) {
                data->turnState = 4;
                self->turnAcceleration = -self->turnAcceleration;
            }
            break;
        case 4:
            headingToPlayer = data->goalHeading;
            if (MatrixBattery_AccelerateTurn(self, data, headingToPlayer) != 0) {
                data->turretTurn = headingToPlayer - self->rotation.heading;
                data->turnState = 0;
            }
            break;
    }
    return (uint8_t)data->turnState;
}

/* 0x800EB460 */
void MatrixBattery_WaitForPlayer(Actor *self)
{
    int angleDiff;
    uint32_t heading;
    int distance;
    Player *player = &g_player;
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    angleDiff = ShortestAngleDelta12(self->rotation.heading, heading);
    if (angleDiff + 512U <= ANGLE_90) {
        distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if (distance < 6144) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (MATRIX_BATTERY_DATA(self)->hurt != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC3EC */
/* The caller ignores the returned model. */
Model *MatrixBattery_SpawnSmoke(uint16_t *position, int kind, int smokeValue)
{
    uint16_t positionZ;
    Model *smoke;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->type = 3;
        smoke->variant = kind;
        smoke->spawnFlags |= 2;
        smoke->position.components.x.parts.units = *position;
        smoke->position.components.y.parts.units = position[1];
        positionZ = position[2];
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->position.components.z.parts.units = positionZ;
        smoke->spawn.values.spawnValue2 = smokeValue;
    }
    return smoke;
}

/* 0x800EC204 */
int MatrixBattery_GetClampedAngle(int y, int x)
{
    int angle = ratan2(y, x);
    if (angle > 256) {
        angle = 256;
    }
    if (angle < -256) {
        angle = -256;
    }
    return angle;
}

extern void (*g_matrixBatterySteps[])(Actor *);

/* 0x800EB368 */
void MatrixBattery_RunStep(Actor *self)
{
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    uint32_t hit;
    uint16_t floorHeight;
    int destroyed;
    hit = data->hit.flags;
    if (data->hitCooldown == 0) {
        if ((hit & HIT_FROM_PLAYER) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if ((hit & HIT_HEAVY) != 0) {
                data->hitCooldown = 20;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            }
            data->hurt = 1;
            destroyed = AddEntityLife(self, -((uint16_t)hit & HIT_DAMAGE));
            if (destroyed != 0) {
                ENTITY_START_STATE(self, 2);
                MatrixBattery_Defeated(self);
                return;
            }
        }
    } else {
        data->hitCooldown--;
    }
    g_matrixBatterySteps[self->step](self);
    MatrixBattery_TurnTowardPlayerByMode(self);
    MatrixBattery_TurnToTargetWithSound(self);
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
}

/* 0x800EB4FC */
void MatrixBattery_FireArcingShells(Actor *self)
{
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    int distance;
    EntityPosition muzzle;
    ArcVelocity velocity;
    switch (self->phase) {
        case 0:
            if (data->barrelPitch != -256) {
                data->goalPitch = -256;
                data->pitchState = 1;
            }
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->turnState = 1;
            ENTITY_START_PHASE(self, 2);
        case 2:
            if (data->turnState == 0 && data->pitchState == 0) {
                ENTITY_START_PHASE(self, 3);
                return;
            }
            break;
        case 3:
            muzzle = MatrixBattery_GetMuzzlePosition(self);
            velocity = CalcArcVelocityAtAngle(&muzzle, &g_player.position.coordinates, data->barrelPitch, 32, -1);
            MatrixBattery_FireShell(self, &muzzle, (ShortVector *)&velocity, 1);
            data->timer = 60;
            ENTITY_START_PHASE(self, 4);
        case 4:
            data->timer--;
            if (data->timer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (distance < 2048) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EB7D8 */
void MatrixBattery_LobShellsAtCloseRange(Actor *self)
{
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    int distance;
    EntityPosition muzzle;
    ArcVelocity velocity;
    switch (self->phase) {
        case 0:
            data->goalPitch = -896;
            data->pitchState = 1;
            data->fired = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->turnState = 1;
            ENTITY_START_PHASE(self, 2);
        case 2:
            if (data->turnState == 0 && data->pitchState == 0) {
                ENTITY_START_PHASE(self, 3);
                return;
            }
            break;
        case 3:
            muzzle = MatrixBattery_GetMuzzlePosition(self);
            velocity = CalcArcVelocityAtAngle(&muzzle, &g_player.position.coordinates, data->barrelPitch, 32, 2400);
            MatrixBattery_FireShell(self, &muzzle, (ShortVector *)&velocity, 3);
            data->timer = 120;
            ENTITY_START_PHASE(self, 4);
        case 4:
            data->timer--;
            if (data->timer == 0) {
                self->phase = 1;
            }
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (distance > 2400) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EB920 */
void MatrixBattery_Defeated(Actor *self)
{
    if (self->step == 0) {
        MatrixBattery_Die(self);
    } else {
        MatrixBattery_FallAndRemove(self);
    }
}

/* 0x800F3E38 */
CollisionShape g_matrixBatteryCollisionShape = { -192, 192, -128, 0, -192, 192 };

/* 0x800F3E50 */
ActorFunc g_matrixBatterySteps[4] = { MatrixBattery_WaitForPlayer, MatrixBattery_FireArcingShells,
                                      MatrixBattery_FireStraightShells, MatrixBattery_LobShellsAtCloseRange };

/* 0x800EC0DC */
int MatrixBattery_DecelerateTurn(Actor *self, MatrixBatteryData *data)
{
    data->turretTurn += self->turnSpeed >> 4;
    self->turnSpeed -= self->turnAcceleration;
    if (((uint16_t)self->turnSpeed ^ self->turnAcceleration) & 0x8000) {
        return -1;
    }
    return 0;
}

/* 0x800EBD08 */
void MatrixBattery_FallAndRemove(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            *(uint32_t *)&self->velocity = 0;
            *(uint32_t *)&self->velocity.z = 0;
            self->velocity.y = -1024;
            self->airborne = 1;
            *(signed char *)&self->parts[0].display |= PART_HIDDEN;
            *(signed char *)&self->parts[1].display |= PART_HIDDEN;
            break;
        case 1:
            break;
        default:
            return;
    }
    self->flags ^= ENTITY_VISIBLE;
    MATRIX_BATTERY_DATA(self)->barrelPitch -= 128;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    self->velocity.y += 64;
    GetEntityFloorHeight((EntityBody *)self);
    if (GetModelPartPosition(self, 2)->y > 0) {
        RemoveActor(self);
    }
}

/* 0x800EAEE8 */
void UpdateMatrixBattery(Actor *self)
{
    unsigned int count;
    PaddedShortVector capsuleStart;
    PaddedShortVector capsuleEnd;
    LongVector rotated;
    PaddedShortVector *smokePoint;
    int smokeKind;
    MatrixBatteryData *data;
    PartAngles *turretPose;
    PartAngles *barrelPose;
    self->previousAnimation = self->animation;
    data = MATRIX_BATTERY_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_matrixBatteryStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        barrelPose = &g_pose.parts[2];
        turretPose = &g_pose.parts[1];
        barrelPose->pitch += data->barrelPitch;
        turretPose->heading += data->turretTurn;
        UpdateAnimationRootTransform(self);
        count = (data->broken != 0) * HIT_NO_LOCK_ON;
        capsuleEnd.x = self->position.components.x.parts.units;
        capsuleStart.x = capsuleEnd.x;
        capsuleEnd.z = self->position.components.z.parts.units;
        capsuleStart.z = capsuleEnd.z;
        capsuleStart.y = self->position.components.y.parts.units - 100;
        capsuleEnd.y = self->position.components.y.parts.units - 525;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        AddHitCapsule(&capsuleStart.x, 40, &capsuleEnd.x, 40, &data->hit,
                      ((uint32_t)self->index << 24) | ((count | HIT_CLASS_ENEMY) & 0x00ffffffu) | HIT_CAPSULE_3_POINTS,
                      HIT_BODY);
        RotateVectorY(&rotated, self->rotation.heading + data->turretTurn, 0, 0, 4096);
        capsuleStart.x += rotated.x >> 16;
        capsuleStart.z += rotated.z >> 16;
        capsuleEnd.x += rotated.x >> 16;
        capsuleEnd.z += rotated.z >> 16;
        capsuleStart.y = self->position.components.y.parts.units - 500;
        capsuleEnd.y = self->position.components.y.parts.units - 740;
        AddHitCapsule(&capsuleStart.x, 37, &capsuleEnd.x, 37, &data->hit,
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | HIT_CAPSULE_3_POINTS),
                      HIT_BODY);
        if (self->life < ((int16_t)self->maxLife >> 1) && (g_frameCounter & 0xf) == 0) {
            if (self->life < ((int16_t)self->maxLife >> 2)) {
                count = 3;
                smokeKind = 0;
            } else {
                count = 2;
                smokeKind = 6;
            }
            smokePoint = g_matrixBatterySmokePoints;
            for (; count-- > 0; smokePoint++) {
                RotateVectorY(&rotated, self->rotation.heading + data->turretTurn, smokePoint->x << 4,
                              smokePoint->y << 4, smokePoint->z << 4);
                capsuleStart.x = (rotated.x >> 16) + self->position.components.x.parts.units;
                capsuleStart.y = (rotated.y >> 16) + self->position.components.y.parts.units;
                capsuleStart.z = (rotated.z >> 16) + self->position.components.z.parts.units;
                MatrixBattery_SpawnSmoke((uint16_t *)&capsuleStart.x, smokeKind, 16);
            }
        }
        if (ACTOR_STATE_DATA(self)->state.stateAndStep != 2) {
            AddShadow((struct EntityBody *)self, 288, 256, 0);
            QueueCollisionProbe(self, 1, -1, 0);
        }
    }
}

/* 0x800EC1C8 */
int MatrixBattery_GetArcSpeedTowardPlayer(Actor *self)
{
    Player *player = &g_player;
    return CalcArcSpeedY(&self->position.coordinates, &player->position.coordinates, -512, 32, -1);
}
