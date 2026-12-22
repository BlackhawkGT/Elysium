#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_helpers.h"
#include "scene_objects.h"
#include "sera.h"
#include "sharukurusu_tarble.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tarble_steps.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F0AA8 */
void Tarble_RunShooterSteps(Actor *self)
{
    uint16_t *tint = &self->tint;
    *tint = ENTITY_TINT_NORMAL;
    if ((TARBLE_DATA(self)->status & TARBLE_IGNORES_HITS) == 0) {
        Tarble_TakeDamage(self, 0);
    }
    g_tarbleShooterSteps[self->step](self);
}

/* 0x800EA1E4 */
uint32_t Tarble_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((TARBLE_DATA(self)->contact & 4) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z = self->velocity.z >> 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EFE18 */
void Tarble_LungerWatchForPlayer(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    EntityPosition *selfPosition;
    int headingDelta;
    uint32_t playerHeading;
    int playerDistance;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    data->wobble += 96;
    selfPosition = &self->position.coordinates;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, selfPosition);
    headingDelta = (self->rotation.heading & ANGLE_MASK) - (playerHeading & ANGLE_MASK);
    if (headingDelta + 2048U > ANGLE_360) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    if (headingDelta + 1024U < ANGLE_180) {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
        if (playerDistance < 2048) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
        if (playerDistance < 1024) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F0858 */
void Tarble_GetUp(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        data->wobble = 0;
        ENTITY_START_PHASE(self, 1);
        self->animation = 8;
        self->animationStatus = 0;
        self->rotation.pitch = 0;
        self->rotation.roll = 0;
        self->velocity.z = 0;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F00B8 */
void Tarble_CrouchAndJump(Actor *self)
{
    uint8_t phase;
    uint16_t frame;
    uint32_t landed;
    Unit *spawned;
    int playerHeading;
    TarbleData *data = (TarbleData *)&self->data;
    phase = self->phase;
    switch (phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            frame = g_frameCounter;
            data->extra.timer = 30;
            if ((frame & 1) != 0) {
                spawned = CreateCommonUnit();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0;
                    spawned->variant = 3;
                    spawned->spawnFlags |= 6;
                    spawned->position.x = self->position.components.x.parts.units;
                    spawned->position.y = self->position.components.y.parts.units;
                    spawned->position.z = self->position.components.z.parts.units;
                    spawned->spawn.values.spawnValue = 0x40;
                }
            }
            break;
        case 1:
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 128);
            self->scale.x = (data->extra.timer & 1) * 32 + 512;
            self->scale.y = 512 - (data->extra.timer & 1) * 32;
            self->scale.z = (data->extra.timer & 1) * 32 + 512;
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ResetScale(self);
                self->animation = 2;
                self->phase++;
                self->velocity.y = -300;
                self->acceleration.y = 64;
                data->status |= TARBLE_NO_FALL | TARBLE_BOUNCES;
                self->moveHeading = 0;
                spawned = CreateStageUnit();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 6;
                    spawned->spawnFlags |= 6;
                    spawned->variant = 1;
                    spawned->phase = 16;
                    spawned->subPhase = 0;
                    spawned->position.x = -20;
                    spawned->position.y = -4;
                    spawned->position.z = -32;
                    spawned->extra.part = 0;
                    spawned->spawn.owner = (EntityBody *)self;
                    self->moveHeading = spawned->index << 8;
                }
                spawned = CreateStageUnit();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 6;
                    spawned->variant = 1;
                    spawned->spawnFlags |= 6;
                    spawned->phase = 16;
                    spawned->subPhase = 0;
                    spawned->position.x = 20;
                    spawned->position.y = 4;
                    spawned->position.z = -32;
                    spawned->extra.part = 0;
                    spawned->spawn.owner = (EntityBody *)self;
                    self->moveHeading |= spawned->index;
                    break;
                }
            }
            break;
        case 2:
            if (self->velocity.y < 0) {
                self->animation = 3;
            }
            landed = Tarble_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                if ((self->moveHeading & 0xff00) != 0) {
                    RemoveUnit(&g_units[(uint8_t)(self->moveHeading >> 8) - UNIT_FIRST_INDEX]);
                }
                if ((self->moveHeading & 0xff) != 0) {
                    RemoveUnit(&g_units[(uint8_t)self->moveHeading - UNIT_FIRST_INDEX]);
                }
                self->moveHeading = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    data->wobble += 256;
}

/* 0x800EFCC0 */
void Tarble_RunLungerSteps(Actor *self)
{
    int leftFloor;
    uint32_t lifted;
    TarbleData *data = TARBLE_DATA(self);
    *(volatile uint16_t *)&self->tint = ENTITY_TINT_NORMAL;
    if ((data->status & TARBLE_IGNORES_HITS) == 0) {
        Tarble_TakeDamage(self, 0);
    }
    g_tarbleLungerSteps[self->step](self);
    leftFloor = Tarble_MoveWithCollision(self);
    if (leftFloor != 0 && (self->airborne = 1, (data->status & TARBLE_NO_FALL) == 0)) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life >= 0) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            ENTITY_START_STATE(self, 3);
            data->status |= TARBLE_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
}

/* 0x800EFDA8 */
void Tarble_LungerHalt(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    Tarble_HaltWithMotion1(self);
    data->status = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EFDE8 */
void Tarble_HaltWithMotion1(Actor *self)
{
    self->animation = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800F07D0 */
void Tarble_LieStunned(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    switch (self->phase) {
        case 0:
            data->wobble = 0;
            data->status = 0xc;
            ENTITY_START_PHASE(self, 1);
            self->animation = 7;
            ACTOR_DATA(self)->velocity.xy = 0;
            ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
            self->pitchSpeed = 0;
            self->pitchAcceleration = 16;
            data->extra.timer = 90;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F08E4 */
void Tarble_StandIdle(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
    }
}

/* 0x800F090C */
void Tarble_FallToFloor(Actor *self)
{
    int landed;
    TarbleData *data = TARBLE_DATA(self);
    data->wobble += 256;
    switch (self->phase) {
        case 0:
            data->status = 0x4c;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = Tarble_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F0B08 */
void Tarble_ShooterHalt(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    Tarble_HaltAndClearGravity(self);
    data->status = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F0B48 */
void Tarble_HaltAndClearGravity(Actor *self)
{
    self->animation = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    *(uint32_t *)&self->acceleration = 0;
    ResetScale(self);
}

/* 0x800F0B74 */
void Tarble_ShooterWatchForPlayer(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    int headingDelta;
    uint32_t playerHeading;
    int playerDistance;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    data->wobble += 96;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    headingDelta = (self->rotation.heading & ANGLE_MASK) - (playerHeading & ANGLE_MASK);
    if (headingDelta + 2048U > ANGLE_360) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    if (headingDelta + 1024U >= ANGLE_180) {
        data->spin = (short)headingDelta;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        return;
    }
    playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (playerDistance < 3072) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F126C */
void Tarble_ShooterFlinch(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 6;
            self->animation = 4;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            ENTITY_START_PHASE(self, 1);
            data->extra.timer = 18;
            data->wobble = 0;
        case 1:
            self->spawn.values.spawnValue += self->velocity.y >> 4;
            self->velocity.y += self->acceleration.y;
            if (self->spawn.values.spawnValue > 0) {
                self->spawn.values.spawnValue = 0;
                self->phase++;
            }
            break;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        if (self->life < 0) {
            ENTITY_START_STATE(self, 4);
            return;
        }
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F13AC */
void Tarble_HeldByPlayer(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    TarbleData *data = TARBLE_DATA(self);
    if (self->phase == 0) {
        self->tint = ENTITY_TINT_NORMAL;
        data->status = 0x41;
        self->phase = 1;
        self->animation = 5;
        ResetScale(self);
        self->rotation.pitch = 0;
        self->rotation.roll = 0;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~TARBLE_NO_HIT_SPHERE;
        data->fallHeading = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.x = 0;
            self->velocity.y = (uint16_t)throwVelocity.y;
            self->velocity.z = (uint16_t)throwVelocity.z;
            data->status |= TARBLE_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->fallHeading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        self->phase = 0;
        self->subPhase = 3;
        Tarble_FallAfterThrow(self);
    }
}

/* 0x800EFF00 */
void Tarble_SpinHopTowardPlayer(Actor *self)
{
    int landed;
    uint32_t playerHeading;
    TarbleData *data = (TarbleData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            data->extra.timer = 32;
            self->animation = 0;
            data->pose = self->animationPose;
        case 1:
            data->extra.timer--;
            self->previousAnimation = ANIMATION_NONE;
            self->animation = 0;
            if (data->extra.timer == 0) {
                self->animation = 1;
                data->extra.timer = 32;
                self->phase++;
                data->pose = 0;
            }
            break;
        case 2:
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 128);
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->velocity.y = -400;
                self->acceleration.y = 64;
                self->phase++;
                data->status |= TARBLE_NO_FALL | TARBLE_BOUNCES;
                data->spin = 4096;
            }
            break;
        case 3:
            data->spin -= 341;
            self->rotation.heading -= 341;
            if (data->spin < 0) {
                self->rotation.heading -= data->spin;
                data->spin = 0;
                self->phase++;
            }
            PlaySoundAt(SOUND_TARBLE_HOP, &self->position.coordinates);
        case 4:
            landed = Tarble_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
    data->wobble += 96;
}

/* 0x800F0C58 */
void Tarble_ShootAtPlayer(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    SceneObject *shot;
    uint32_t pitch;
    int headingDelta;
    uint32_t playerHeading;
    int playerDistance;
    EntityPosition aimPoint;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
        data->extra.timer = 1;
    }
    data->wobble += 256;
    data->extra.timer--;
    if (data->extra.timer == 0) {
        shot = CreateStageObject();
        if (shot != 0) {
            shot->spawnFlags |= 2;
            shot->flags = 1;
            shot->type = 0;
            shot->position = self->position;
            shot->position.components.y.parts.units -= 80;
            shot->position.components.x.parts.units =
                shot->position.components.x.parts.units -
                (short)(((int)(short)g_sinTable64[self->rotation.heading >> 6 & 0x3f] << 6) >> 12);
            shot->position.components.z.parts.units =
                shot->position.components.z.parts.units -
                (short)(((int)(short)g_cosTable64[self->rotation.heading >> 6 & 0x3f] << 6) >> 12);
            SCENE_OBJECT_DATA(shot)->velocity.xy = 0;
            shot->velocity.z = -768;
            aimPoint = g_player.position.coordinates;
            pitch = GetPitchTo(&self->position.coordinates, &aimPoint);
            shot->rotation.pitch = (short)pitch + ANGLE_180;
            shot->rotation.heading = self->rotation.heading;
            shot->rotation.roll = 0;
            shot->spawn.values.spawnValue = 0x96;
            shot->spawn.settings.spawnSetting3 = g_entityStats[self->type]->shotDamage;
        }
        data->extra.timer = 60;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    headingDelta = (self->rotation.heading & ANGLE_MASK) - (playerHeading & ANGLE_MASK);
    if (headingDelta + 2048U > ANGLE_360) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    if (headingDelta + 1024U >= ANGLE_180) {
        data->spin = (short)headingDelta;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if (headingDelta + 128U >= 256) {
        data->spin = (short)headingDelta;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        return;
    }
    playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (playerDistance > 3072) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F1B5C */
uint32_t Tarble_SetWallAndFloorHitFlags(Actor *self)
{
    uint32_t collision;
    TarbleData *data = TARBLE_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->contact |= TARBLE_CONTACT_WALL_X;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->contact |= TARBLE_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contact |= 4;
        }
    }
    return 0;
}

/* 0x800F03E4 */
void Tarble_LungeUntilWall(Actor *self)
{
    int bouncesLeft;
    int swayStep;
    Unit *effect;
    int landed;
    TarbleData *data = (TarbleData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0x24;
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            data->swayAngle = 0;
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                data->swayStep = 64;
            } else {
                data->swayStep = -64;
            }
            self->velocity.z = -896;
            PlaySoundAt(SOUND_TARBLE_LUNGE, &self->position.coordinates);
            return;
        case 1:
            data->wobble += 256;
            if ((g_frameCounter & 1) != 0 && (effect = CreateCommonUnit()) != 0) {
                effect->flags = 1;
                effect->type = 0;
                effect->variant = 3;
                effect->spawnFlags |= 6;
                effect->position.x = self->position.components.x.parts.units;
                effect->position.y = self->position.components.y.parts.units;
                effect->position.z = self->position.components.z.parts.units;
                effect->spawn.values.spawnValue = 0x40;
            }
            if ((data->contact & (TARBLE_CONTACT_WALL_X | TARBLE_CONTACT_WALL_Z)) != 0) {
                bouncesLeft = data->bouncesLeft - 1;
                data->bouncesLeft = bouncesLeft;
                if ((signed char)bouncesLeft == 0) {
                    self->animation = 6;
                    data->bouncesLeft = 3;
                    self->phase = 4;
                    self->subPhase = 1;
                } else {
                    self->phase = 2;
                }
                self->velocity.z = 320;
                self->velocity.y = -320;
                self->acceleration.y = 64;
                self->airborne = 1;
                data->status = (data->status & ~TARBLE_ATTACKING) | (TARBLE_NO_FALL | TARBLE_BOUNCES);
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                return;
            }
            swayStep = data->swayStep;
            if (swayStep > 0) {
                if (data->swayAngle > 256)
                    data->swayStep = -swayStep;
            } else if (data->swayAngle < -256)
                data->swayStep = -swayStep;
            data->swayAngle += data->swayStep;
            self->rotation.heading += data->swayStep;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            return;
        case 2:
            data->wobble += 256;
            landed = Tarble_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 0;
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                data->extra.timer = 60;
                ACTOR_DATA(self)->velocity.xy = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            data->wobble += 96;
            switch ((int)data->extra.timer / 15) {
                case 1:
                case 2:
                    self->rotation.roll += 16;
                    break;
                case 0:
                case 3:
                    self->rotation.roll -= 16;
            }
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->rotation.roll = 0;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 7;
                self->phase++;
            }
        case 5:
            data->wobble += 256;
            landed = Tarble_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                if (self->subPhase != 0) {
                    self->subPhase--;
                    return;
                }
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                ACTOR_DATA(self)->velocity.xy = 0;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F14EC */
void Tarble_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint32_t landed;
    if (((TARBLE_DATA(self)->hit.flags & HIT_BODY) != 0) && (self->life >= 0)) {
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        self->life = -1;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
    }
    landed = Tarble_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase != 0) {
            self->subPhase--;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        } else {
            if (self->life >= 0) {
                self->rotation.heading -= ANGLE_90;
                self->rotation.pitch = 0;
                self->animation = 7;
                ENTITY_START_STATE(self, 0x501);
            } else {
                ENTITY_START_STATE(self, 4);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Tarble_MoveWithCollision(self);
}

/* 0x800F1678 */
void Tarble_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int phase;
    short deathTimer;
    TarbleData *data = TARBLE_DATA(self);
    Model *explosion;
    phase = self->phase;
    self->tint = ENTITY_TINT_FLASH;
    if (phase == 0) {
        self->phase = 1;
        data->extra.timer = 30;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 30;
        }
        self->acceleration.y = 64;
        self->animation = 4;
        CountEnemyDefeat();
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->extra.timer < 15) {
        data->status |= TARBLE_NO_LOCK_ON;
    }
    deathTimer = data->extra.timer - 1;
    data->extra.timer = deathTimer;
    if (deathTimer == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Tarble_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F09A8 */
void Tarble_FlipFromHit(Actor *self)
{
    int landed;
    TarbleData *data = TARBLE_DATA(self);
    if (self->phase == 0) {
        data->status = 0x4e;
        self->animation = 3;
        self->rotation.heading = data->fallHeading + ANGLE_180;
        self->rotation.pitch = ANGLE_360;
        self->rotation.roll = 0;
        data->extra.pitch = self->rotation.pitch;
        self->velocity.x = 0;
        self->velocity.y = -1024;
        self->acceleration.y = 64;
        self->velocity.z = -64;
        self->airborne = 1;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
        ENTITY_START_PHASE(self, 1);
    }
    data->wobble += 256;
    data->extra.pitch -= 128;
    self->rotation.pitch = data->extra.pitch;
    landed = Tarble_FallAndBounce(self, (int)data->fallHeading);
    if (landed != 0) {
        self->rotation.pitch = 0;
        self->airborne = 0;
        self->velocity.y = 0;
        if (self->life < 0) {
            ENTITY_START_STATE(self, 4);
            return;
        }
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0E94 */
void Tarble_HopToFacePlayer(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    int turnStep;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 2;
            self->velocity.y = -400;
            self->acceleration.y = 64;
            self->spawn.values.spawnValue = 0;
            data->fallHeading = data->spin;
            if (data->spin < 0) {
                data->fallHeading *= -1;
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            PlaySoundAt(SOUND_TARBLE_HOP, &self->position.coordinates);
            break;
        case 1:
            turnStep = data->fallHeading / 6;
            data->spin += turnStep;
            self->rotation.heading += turnStep;
            if (data->spin > 0) {
                self->rotation.heading -= data->spin;
                data->spin = 0;
                self->phase = 3;
            }
            break;
        case 2:
            turnStep = data->fallHeading / 6;
            data->spin -= turnStep;
            self->rotation.heading -= turnStep;
            if (data->spin < 0) {
                self->rotation.heading -= data->spin;
                data->spin = 0;
                self->phase = 3;
            }
            break;
    }
    if (self->velocity.y < 0) {
        self->animation = 3;
    }
    data->wobble += 256;
    self->spawn.values.spawnValue += self->velocity.y >> 4;
    self->velocity.y += self->acceleration.y;
    if (self->spawn.values.spawnValue > 0) {
        self->spawn.values.spawnValue = 0;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F1080 */
void Tarble_SmallHopToFacePlayer(Actor *self)
{
    TarbleData *data = TARBLE_DATA(self);
    int turnStep;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 2;
            self->velocity.y = -200;
            self->acceleration.y = 64;
            self->spawn.values.spawnValue = 0;
            data->fallHeading = data->spin;
            if (data->spin < 0) {
                data->fallHeading *= -1;
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            PlaySoundAt(SOUND_TARBLE_HOP, &self->position.coordinates);
            break;
        case 1:
            turnStep = data->fallHeading / 3;
            data->spin += turnStep;
            self->rotation.heading += turnStep;
            if (data->spin > 0) {
                self->rotation.heading += data->spin;
                data->spin = 0;
                self->phase = 3;
            }
            break;
        case 2:
            turnStep = data->fallHeading / 3;
            data->spin -= turnStep;
            self->rotation.heading -= turnStep;
            if (data->spin < 0) {
                self->rotation.heading += data->spin;
                data->spin = 0;
                self->phase = 3;
            }
            break;
    }
    if (self->velocity.y < 0) {
        self->animation = 3;
    }
    data->wobble += 256;
    self->spawn.values.spawnValue += self->velocity.y >> 4;
    self->velocity.y += self->acceleration.y;
    if (self->spawn.values.spawnValue > 0) {
        self->spawn.values.spawnValue = 0;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF8E0 */
void UpdateTarble(Actor *self)
{
    TarbleData *data;
    int value;
    EntityStats *stats;
    PartPosition *partPosition;
    uint32_t noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    data = (TarbleData *)&self->data;
    Tarble_SetWallAndFloorHitFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_tarbleStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (int)(signed char)data->pose);
        }
        g_poseParts[1].heading += data->wobble;
        UpdateAnimationRootTransform(self);
        stats = g_entityStats[self->type];
        value = (signed char)data->status;
        partPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((value & TARBLE_NO_HIT_SPHERE) == 0) {
            noLockOn = ((value & TARBLE_NO_LOCK_ON) != 0) << 19;
            if (self->state != 4) {
                if ((value & TARBLE_HURTS_ON_TOUCH) == 0) {
                    if ((value & TARBLE_ATTACKING) == 0) {
                        hitKind = HIT_BODY;
                        damage = stats->contactDamage;
                    } else {
                        hitKind = HIT_ATTACK | HIT_KNOCKDOWN;
                        damage = stats->attackDamage;
                    }
                    AddHitSphere(
                        &partPosition->x, &data->hit,
                        ((uint32_t)self->index << 24 |
                         ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                            (((uint32_t)stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) | 0x12,
                        hitKind | damage);
                } else {
                    AddHitSphere(&partPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                                 stats->stunDamage | HIT_FROM_PLAYER);
                }
            } else {
                AddHitSphere(&partPosition->x, &data->hit,
                             ((uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu)) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x12),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 3 && self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

extern ActorFunc g_tarbleLiftedSteps[];

/* 0x800F1370 */
void Tarble_RunLiftedSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_tarbleLiftedSteps, step)(self);
}

/* 0x800F1864 */
int Tarble_TakeDamage(Actor *self, int unused)
{
    uint32_t hit;
    int damage;
    int damageTaken;
    TarbleData *data = (TarbleData *)&self->data;
    hit = TARBLE_DATA(self)->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        damageTaken = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damageTaken = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damageTaken = damage;
        }
        if ((hit & HIT_HEAVY) != 0) {
            ResetScale(self);
            data->fallHeading = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            damageTaken = damage;
            switch (self->variant) {
                case 0:
                    self->step = 9;
                    ENTITY_RESET_PHASE(self);
                    break;
                case 1:
                    self->step = 5;
                    ENTITY_RESET_PHASE(self);
                    break;
            }
        }
        if (AddEntityLife(self, -damageTaken) != 0) {
            switch (self->variant) {
                case 0:
                    if ((hit & HIT_HEAVY) != 0) {
                        self->step = 9;
                        ENTITY_RESET_PHASE(self);
                    } else {
                        ENTITY_START_STATE(self, 4);
                    }
                    break;
                case 1:
                    ENTITY_START_STATE(self, 4);
                    break;
            }
            return -1;
        }
    }
    return 0;
}

/* 0x800F19A4 */
uint32_t Tarble_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    TarbleData *data = TARBLE_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= TARBLE_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= TARBLE_CONTACT_WALL_Z;
        }
        if ((data->status & TARBLE_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= TARBLE_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= TARBLE_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (result - self->position.components.y.parts.units > 16) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        QueueCollisionBody(self);
        return 0;
    }
    if ((data->status & TARBLE_BOUNCES) == 0 && (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800EFB38 */
void Tarble_Init(Actor *self)
{
    TarbleData *data;
    int type;
    EntityStats *stats;
    int floorHeight;
    int attached;
    int value;
    int life;
    data = (TarbleData *)&self->data;
    self->flags |= ENTITY_VISIBLE;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    value = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = value | ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_tarbleCollisionShape;
    self->extraCollisionShapes = g_tarbleExtraCollisionShapes;
    switch (self->variant) {
        case 0:
            self->extraCollisionShapeCount = 2;
            break;
        case 1:
            self->extraCollisionShapeCount = 0;
            break;
    }
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->bouncesLeft = (NEXT_RANDOM2() & 3) + 1;
    data->pose = 0;
    switch (self->variant) {
        case 0:
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
            ENTITY_START_STATE(self, 1);
            break;
        case 1:
            ENTITY_START_STATE(self, 2);
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
        TrackSpawnFromActiveSpawner((unsigned char *)self, (short)(signed char)self->spawn.settings.spawnSetting4);
    }
}

/* 0x80107ADC */
CollisionShape g_tarbleCollisionShape = { -32, 32, -160, 0, -32, 32 };
