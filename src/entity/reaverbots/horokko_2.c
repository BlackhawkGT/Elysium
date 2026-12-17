#include "actor_animation_status.h"
#include "horokko_state2.h"
#include "horokko_attack.h"
#include "long_vector_views.h"
#include "spawn_track.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "golbesh_horokko.h"
#include "horokko_airborne.h"
#include "main_flow_functions.h"
#include "main_resource_table_flags.h"
#include "mammoo.h"
#include "menu_data.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "entity_dispatch.h"
#include "horokko_contacts.h"
#include "save_state_views.h"
#include "sound_names.h"
#include "entity_model_parts.h"
void Golbesh_FlyAfterThrow();


/* 0x800EA4C8 */
void Horokko_ReturnHome(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint16_t *speed;
    int reached;
    uint32_t found;
    uint32_t heading;
    int distance;
    EntityPosition home;
    if (self->phase == 0) {
        HOROKKO_DATA(self)->status = 4;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    speed = (uint16_t *)&self->velocity.z;
    reached = ApproachMagnitude(speed, -16, 384);
    if (reached != 0) {
        self->velocity.z = -384;
    }
    home.x.value = (uint32_t)(int32_t) * (short *)&self->pitchAcceleration << 16;
    home.z.value = (uint32_t)(int32_t) * (short *)&self->turnAcceleration << 16;
    heading = GetHeadingTo(&home, &self->position.coordinates);
    NEXT_RANDOM2();
    TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, (int)g_horokkoHomeTurnRates[g_randomSeed & 0xf]);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)(short)*speed);
    found = FindEntityInNearbyCells((EntityBody *)self, &data->turnDirectionData.nearbyLink, 0);
    if (found != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distance < 700) {
        data->mode = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E9450 */
void Horokko_RiseFromGround(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_horokkoRiseSteps[self->step](self);
    if (((signed char)self->animationEvents & 0x80) != 0) {
        PlaySoundAt(SOUND_HOROKKO_STEP, &self->position.coordinates);
    }
}

/* 0x800EA608 */
void Horokko_Flinch(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hitWall;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        *(volatile uint8_t *)&data->status = 6;
        self->animation = 0;
        self->velocity.z = 0;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (self->airborne == 0) {
            Horokko_SetStepFromMode(self);
        }
    }
    if (self->airborne == 0) {
        return;
    }
    hitWall = Golbesh_FlyUntilWallHit(self, (int)self->rotation.heading);
    if (hitWall != 0) {
        self->airborne = 0;
        self->velocity.y = 0;
    }
}

/* 0x800E9110 */
void JumpingHorokko_Flinch(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hitWall;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        *(volatile uint8_t *)&data->status = 6;
        self->animation = 0;
        self->velocity.z = 0;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (self->airborne == 0) {
            SetStateFromVariantA(self);
        }
    }
    if (self->airborne == 0) {
        return;
    }
    hitWall = Golbesh_FallAndBounce(self, (int)self->rotation.heading);
    if (hitWall != 0) {
        self->airborne = 0;
        self->velocity.y = 0;
    }
}

/* 0x800E9BE4 */
void Horokko_MoveAroundPartner(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    int moveFlags;
    EntityBody *partner;
    int angle;
    partner = (EntityBody *)GetEntityFromLink(data->turnDirectionData.nearbyLink);
    angle = 0;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            ChooseRelativeMoveDirection(self, &data->turnDirectionData.nearbyLink);
            self->acceleration.z = -16;
        case 1:
            moveFlags = data->turnDirectionData.nearbyLink;
            if ((moveFlags & RELATIVE_MOVE_FLANK) != 0) {
                angle = GetFlankHeading(self, partner, &data->turnDirectionData.nearbyLink, 300);
            }
            if ((moveFlags & RELATIVE_MOVE_SPEED_UP) != 0) {
                AccelerateToSpeedXZ((EntityBody *)self, 512);
            }
            if ((moveFlags & RELATIVE_MOVE_SLOW_DOWN) != 0) {
                DecelerateToSpeedXZ(self, 256);
            }
            if ((signed char)partner->flags == 0) {
                ENTITY_START_PHASE(self, 2);
            } else {
                int targetX = partner->position.components.x.parts.units >> 8;
                int targetZ = partner->position.components.z.parts.units >> 8;
                if ((self->position.components.x.parts.units >> 8) != targetX ||
                    (self->position.components.z.parts.units >> 8) != targetZ) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            if (ApproachMagnitude(&self->velocity.z, -16, 384) != 0) {
                Horokko_SetStepFromMode(self);
            }
            break;
    }
    TurnEntityToward((struct EntityBody *)self, angle, 64);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

void Horokko_AbandonedMine_MoveAroundPartner(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    int moveFlags;
    EntityBody *partner;
    int angle;
    partner = (EntityBody *)GetEntityFromLink(data->turnDirectionData.nearbyLink);
    angle = 0;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            ChooseRelativeMoveDirection(self, &data->turnDirectionData.nearbyLink);
            self->acceleration.z = -16;
        case 1:
            moveFlags = data->turnDirectionData.nearbyLink;
            if ((moveFlags & RELATIVE_MOVE_FLANK) != 0) {
                angle = GetFlankHeading(self, partner, &data->turnDirectionData.nearbyLink, 300);
            }
            if ((moveFlags & RELATIVE_MOVE_SPEED_UP) != 0) {
                AccelerateToSpeedXZ((EntityBody *)self, 512);
            }
            if ((moveFlags & RELATIVE_MOVE_SLOW_DOWN) != 0) {
                DecelerateToSpeedXZ(self, 256);
            }
            if ((signed char)partner->flags == 0) {
                ENTITY_START_PHASE(self, 2);
            } else {
                int targetX = partner->position.components.x.parts.units >> 8;
                int targetZ = partner->position.components.z.parts.units >> 8;
                if ((self->position.components.x.parts.units >> 8) != targetX ||
                    (self->position.components.z.parts.units >> 8) != targetZ) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            if (ApproachMagnitude(&self->velocity.z, -16, 384) != 0) {
                SetStateFromVariantA(self);
            }
            break;
    }
    TurnEntityToward((struct EntityBody *)self, angle, 64);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800E963C */
void Horokko_TurnTowardHome(Actor *self)
{
    uint32_t heading;
    short spawnPoint[4];
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        data->extra.timer = 1;
        self->animation = 0;
    }
    heading = GetHeadingToSpawner(self, spawnPoint);
    TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, 32);
    data->extra.timer--;
    if (data->extra.timer == 0) {
        ENTITY_START_STATE(self, 2);
    }
    Golbesh_MoveWithCollision(self);
}

/* 0x800EA5F0 */
void Horokko_Fall(Actor *self)
{
    uint32_t hitWall;
    HorokkoData *data = HOROKKO_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x4d;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            hitWall = Golbesh_FlyUntilWallHit(self, (int)self->rotation.heading);
            if (hitWall != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                Horokko_SetStepFromMode(self);
            }
    }
}

/* 0x800EAF98 */
void Horokko_PushedBack(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        *(volatile uint8_t *)&data->status = 2;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
        self->velocity.x = 0;
        self->velocity.z = -384;
        self->acceleration.z = 64;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)data->turnSpeed, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    self->velocity.z += self->acceleration.z;
    if (0 <= self->velocity.z) {
        Horokko_SetStepFromMode(self);
    }
}

/* 0x800E9FC4 */
void Horokko_StartCircling(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    Horokko_StartMovingForward(self);
    data->status = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EAE38 */
void Horokko_KnockedBack(Actor *self)
{
    uint8_t updatedFlags;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 6;
        self->animation = 2;
        self->rotation.heading = (uint16_t)data->turnSpeed;
        self->velocity.x = 0;
        self->velocity.z = -672;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
        data->extra.timer = 6;
        data->hitsLeft = 3;
        if (self->life < 0) {
            updatedFlags = data->status | HOROKKO_NO_FALL;
        } else {
            updatedFlags = data->status & ~HOROKKO_NO_FALL;
        }
        data->status = updatedFlags;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if (self->life >= 0) {
        if (data->extra.timer != 0) {
            data->extra.timer--;
        }
        if ((data->extra.timer == 0) && (self->airborne == 0)) {
            Horokko_SetStepFromMode(self);
            return;
        }
    } else {
        data->extra.timer--;
        if ((data->extra.timer == 0) || (self->airborne != 0)) {
            ENTITY_START_STATE(self, 4);
        }
    }
}

/* 0x800EB2EC */
void Horokko_Carried(Actor *self)
{
    int release;
    LongVectorHalves orientation;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->phase = 1;
        self->animation = 5;
        ResetScale(self);
        UntrackSpawn(self);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~HOROKKO_NO_HIT_SPHERE;
        self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
        data->turnSpeed = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&orientation.vector, 0, 0xffffff00, 0xfffffc80);
            self->velocity.x = 0;
            self->velocity.y = orientation.halves.y.low;
            self->velocity.z = orientation.halves.z.low;
            data->status |= HOROKKO_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->turnSpeed;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Golbesh_FlyAfterThrow(self);
    }
}

/* 0x800EA864 */
void Horokko_JumpAtPlayer(Actor *self)
{
    uint32_t hitWall;
    uint32_t heading;
    uint32_t jumpSpeed;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &PLAYER_DATA(&g_player)->player;
    switch (self->phase) {
        case 0:
            data->status = 0x48;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            data->extra.timer = 30;
        case 1:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            self->rotation.heading = (short)heading;
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                ResetScale(self);
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 2;
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            *(uint32_t *)&self->velocity = 0;
            self->rotation.heading = (short)heading;
            self->velocity.x = 0;
            jumpSpeed = CalcArcSpeedY(&self->position.coordinates, &player->position.coordinates, 768, 64, 1024);
            self->velocity.y = (short)jumpSpeed;
            self->velocity.z = -768;
            self->airborne = 1;
        case 3:
            data->status |= HOROKKO_ATTACKING;
            hitWall = Golbesh_FlyUntilWallHit(self, (int)self->rotation.heading);
            if (hitWall != 0) {
                Horokko_SetStepFromMode(self);
                self->airborne = 0;
                self->velocity.y = 0;
            }
    }
    RaiseAreaSignal((int)data->areaSignal, 1);
}

/* 0x800EA678 */
void Horokko_ShakeThenLunge(Actor *self)
{
    uint32_t heading;
    HorokkoData *data = (HorokkoData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            data->extra.timer = 90;
            NEXT_RANDOM2();
            data->waitTimer = g_horokkoWaitTimes[g_randomSeed & 0xf];
        case 1:
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->rotation.heading = (short)heading;
            self->scale.x = ((data->extra.timer & 1) << 5) + 512;
            self->scale.y = 512 - ((data->extra.timer & 1) << 5);
            self->scale.z = ((data->extra.timer & 1) << 5) + 512;
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                ResetScale(self);
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 2;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->rotation.heading = (short)heading;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -768;
            data->extra.timer = 15;
            PlaySoundAt(SOUND_HOROKKO_LUNGE, &self->position.coordinates);
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            data->status |= HOROKKO_ATTACKING;
    }
    RaiseAreaSignal((int)data->areaSignal, 1);
}

/* 0x800E9E2C */
void Horokko_Fight(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    int moveResult;
    uint32_t lifted;
    int distance;
    self->tint = ENTITY_TINT_NORMAL;
    if ((data->status & HOROKKO_IGNORES_HITS) == 0) {
        Horokko_ApplyHitDamage(self);
    }
    g_horokkoFightSteps[self->step](self);
    if (((signed char)self->animationEvents & 0x80) != 0) {
        PlaySoundAt(SOUND_HOROKKO_STEP, &self->position.coordinates);
    }
    moveResult = Golbesh_MoveWithCollision(self);
    if (moveResult != 0) {
        self->airborne = 1;
        if ((data->status & HOROKKO_NO_FALL) == 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    } else {
        if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) != 0 &&
            (data->status & HOROKKO_IGNORES_WALLS) == 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (0 <= self->life) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            ENTITY_START_STATE(self, 3);
            data->status |= HOROKKO_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
    if (((self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) && (self->airborne == 0)) {
        distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
        if (distance > 1536) {
            if (--data->attackSignalData.farTimer <= 0) {
                ENTITY_START_STATE(self, 5);
            }
        } else {
            data->attackSignalData.farTimer = 30;
        }
    }
}

/* 0x800E94B8 */
void Horokko_FallToFloor(Actor *self)
{
    int16_t timerRemainder;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int floorHeight;
    uint32_t zone;
    PartPosition *partPosition;
    HorokkoData *data = (HorokkoData *)&self->data;
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        data->extra.timer = 0;
        PlaySoundAt(SOUND_RISE_FROM_GROUND, &self->position.coordinates);
    }
    self->position.components.y.parts.units -= 12;
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    if (floorHeight > self->position.components.y.parts.units) {
        self->position.components.y.parts.units = floorHeight;
    }
    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    timerRemainder = data->extra.timer % 3;
    if (timerRemainder == 0) {
        zone = GetMapCellZone(&self->position.coordinates);
        NEXT_RANDOM2();
        partPosition = GetModelPartPosition(self, (g_randomSeed & 3) + 1);
        SpawnSmokePuffVariant5At(partPosition->x, floorHeight - 10, partPosition->z, zone);
        if (data->extra.timer == 0) {
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
        }
    }
    data->extra.timer++;
}

/* 0x800F0C38 */
uint8_t g_horokkoWaitTimes[16] = {
    60, 90, 60, 120, 60, 120, 60, 90, 60, 90, 60, 120, 60, 120, 60, 90,
};

/* 0x800E9940 */
void Horokko_CirclePlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &PLAYER_DATA(&g_player)->player;
    short *speed;
    uint32_t result;
    uint32_t heading;
    int playerDistance;
    uint32_t signal;
    uint32_t playerHeading;
    uint32_t random;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    heading = GetCircleHeadingAroundPlayer(self, &data->turnDirectionData.nearbyLink, 500, 700);
    speed = &self->velocity.z;
    if (ApproachMagnitude(speed, -16, 384) != 0) {
        *speed = -384;
    }
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)(short)*speed);
    result = FindEntityInNearbyCells((EntityBody *)self, &data->turnDirectionData.nearbyLink, 0);
    if (result != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
    if (data->waitTimer != 0) {
        data->waitTimer--;
    }
    if (data->waitTimer == 0 && (random = NEXT_RANDOM2(), ((0x2c0 >> (random & 0xf)) & 1) != 0)) {
        if ((self->variant & 0x80) == 0) {
            if (playerDistance < 700 && (self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
                signal = ReadAreaSignal((int)data->areaSignal, 0);
                if ((signal & 1) == 0) {
                    RaiseAreaSignal((int)data->areaSignal, 1);
                    self->step = 4;
                    ENTITY_RESET_PHASE(self);
                }
            }
        } else {
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            result = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
            if (result + 384 < 768 && playerDistance < 1400 && (self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
                signal = ReadAreaSignal((int)data->areaSignal, 0);
                if ((signal & 1) == 0) {
                    RaiseAreaSignal((int)data->areaSignal, 1);
                    self->step = 13;
                    ENTITY_RESET_PHASE(self);
                }
            }
        }
    }
    if (((data->mode == 3) && (result == 0)) &&
        ((random = NEXT_RANDOM2(), ((0x80 >> (random & 0xf)) & 1) != 0 && (1536 < playerDistance)))) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

extern ActorFunc g_horokkoCarriedSteps[];

/* 0x800EAB54 */
void Horokko_RunCarriedSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_horokkoCarriedSteps, step)(self);
}
