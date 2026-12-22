#include "actor_state_views.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "frongel.h"
#include "frongel_manda_steps.h"
#include "frongel_manda_variant_steps.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "weapon_shot_states.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

void Frongel_MandaRuins_FallAfterThrow(Actor *self);

/* 0x800F8F3C */
uint32_t Frongel_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((FRONGEL_DATA(self)->moveEvents & 4) != 0) {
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

/* 0x800F70C8 */
uint32_t Frongel_MandaRuins_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((FRONGEL_DATA(self)->contact & 4) != 0) {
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

/* 0x800F6DD8 */
void Frongel_MandaRuins_RunCarriedStep(Actor *self)
{
    self->tint = FRONGEL_DATA(self)->glow >> 1 | 0x4200;
    g_frongelMandaRuinsCarriedSteps[self->step](self);
}

/* 0x800F8440 */
void Frongel_Variant1_FallToFloor(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    uint8_t mode;
    int landed;
    switch (self->phase) {
        case 0:
            data->swingBits = 0x4c;
            self->phase = 1;
            self->animation = 0;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = Frongel_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                mode = self->variant & 0xf;
                self->velocity.y = 0;
                switch (mode) {
                    case 0:
                        self->step = 9;
                        break;
                    case 1:
                        self->step = 1;
                        ENTITY_RESET_PHASE(self);
                        return;
                    case 2:
                        self->step = 5;
                        ENTITY_RESET_PHASE(self);
                        return;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F7FDC */
void Frongel_Variant1_HopAndTurnAround(Actor *self)
{
    FrongelData *data = (FrongelData *)&self->data;
    switch (self->phase) {
        case 0:
            data->swingBits = 8;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            data->swingHeight = self->spawn.values.spawnValue - data->swingHeight;
            data->hurtTimer += 2048;
            data->waitingData.swingReversed ^= 1;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->phase++;
            }
            break;
        case 2:
            PlaySoundAt(SOUND_FRONGEL_JUMP, &self->position.coordinates);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            self->phase++;
        case 3:
            self->velocity.z = 0;
            self->velocity.y = -512;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->phase++;
            self->animation = 2;
            return;
        case 4:
            if (Frongel_FallAndBounce(self, self->rotation.heading) != 0) {
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->animation = 3;
                self->phase++;
                self->rotation.heading = data->hurtTimer;
                return;
            }
            self->rotation.heading += 102;
            return;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                switch (self->variant & 0xf) {
                    case 0:
                    case 1:
                        self->step = 2;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 2:
                        self->step = 5;
                        ENTITY_RESET_PHASE(self);
                        break;
                }
            }
            break;
    }
}

/* 0x800F7974 */
void Frongel_Variant1_WaitForPlayer(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    EntityPosition *selfPosition;
    int headingDelta;
    uint32_t playerHeading;
    int playerDistance;
    if (self->phase == 0) {
        data->swingBits = 8;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    NEXT_RANDOM2();
    if ((g_randomSeed & 0x1f) == 0) {
        PlaySoundAt(SOUND_FRONGEL_CRY, &self->position.coordinates);
    }
    selfPosition = &self->position.coordinates;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, selfPosition);
    headingDelta = (self->rotation.heading & ANGLE_MASK) - ((uint32_t)playerHeading & ANGLE_MASK);
    if (ANGLE_360 < headingDelta + 2048U) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    if (headingDelta + 1024U < ANGLE_180) {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
        if (playerDistance < 3584) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
        if (playerDistance < 1792) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F69F0 */
void Frongel_MandaRuins_LeapUp(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    int landed;
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0x4e;
            self->animation = 11;
            ENTITY_START_PHASE(self, 1);
            self->velocity.z = 0;
            self->velocity.y = -512;
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            self->airborne = 1;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 12;
                self->phase++;
                PlaySoundAt(SOUND_FRONGEL_HOP, &self->position.coordinates);
            }
        case 2:
            landed = Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->animation = 13;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if ((data->movement.signals.mode & 1) == 0) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F6318 */
void Frongel_MandaRuins_JumpHigh(Actor *self)
{
    uint32_t randomTurn;
    int landed;
    uint32_t playerHeading;
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0x6c;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 4;
            self->phase++;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->phase++;
        case 2:
            PlaySoundAt(SOUND_FRONGEL_JUMP, &self->position.coordinates);
            NEXT_RANDOM2();
            randomTurn = g_randomSeed & 0x3f;
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (int)playerHeading - randomTurn,
                             self->spawn.settings.spawnSetting3 + 512);
            self->velocity.z = -24;
            self->velocity.y = -1200;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->phase++;
            self->animation = 5;
            return;
        case 3:
            landed = Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F8568 */
void Frongel_Variant1_LeapUp(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    int landed;
    switch (self->phase) {
        case 0:
            data->swingBits = 0xe;
            self->animation = 11;
            ENTITY_START_PHASE(self, 1);
            self->velocity.z = 0;
            self->velocity.y = -512;
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            self->airborne = 1;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 12;
                self->phase++;
                PlaySoundAt(SOUND_FRONGEL_JUMP, &self->position.coordinates);
            }
        case 2:
            landed = Frongel_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->animation = 13;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
                self->variant &= 0xf0;
            }
    }
}

/* 0x800F5EC8 */
void Frongel_MandaRuins_WaitForPlayer(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    EntityPosition *selfPosition;
    int headingDelta;
    uint32_t playerHeading;
    int playerDistance;
    if (self->phase == 0) {
        data->behaviorFlags = 0;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    NEXT_RANDOM2();
    if ((g_randomSeed & 0x1f) == 0) {
        PlaySoundAt(SOUND_FRONGEL_CRY, &self->position.coordinates);
    }
    selfPosition = &self->position.coordinates;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, selfPosition);
    headingDelta = (self->rotation.heading & ANGLE_MASK) - ((uint32_t)playerHeading & ANGLE_MASK);
    if (ANGLE_360 < headingDelta + 2048U) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    if (headingDelta + 1024U < ANGLE_180) {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
        if (playerDistance < 3072) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    } else {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
        if (playerDistance < 1536) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (((data->movement.signals.signalBits & 4) != 0) && (self->airborne == 0)) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F7E44 */
void Frongel_Variant1_JumpAlongWithPlayer(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    uint8_t step;
    switch (self->phase) {
        case 0:
            data->swingBits = 0x2c;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 4;
            self->phase = 2;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->phase++;
        case 2:
            PlaySoundAt(SOUND_FRONGEL_JUMP, &self->position.coordinates);
            self->velocity.z = 0;
            self->velocity.y = -800;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->phase++;
            self->animation = 5;
            return;
        case 3:
            if (g_playerVelocityY < 0) {
                self->velocity.y -= 32;
            } else {
                self->velocity.y += 32;
            }
        case 4:
            if (Frongel_FallAndBounce(self, self->rotation.heading) != 0) {
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->phase++;
                self->animation = 6;
                return;
            }
            break;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                switch (self->variant & 0xf) {
                    case 0:
                        step = 9;
                        break;
                    case 1:
                        step = 2;
                        break;
                    case 2:
                        step = 5;
                        break;
                    default:
                        return;
                }
                self->step = step;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F8690 */
void Frongel_Variant1_HopTowardPlayer(Actor *self)
{
    uint32_t landed;
    uint32_t playerHeading;
    int playerDistance;
    Player *player;
    FrongelData *data = FRONGEL_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            data->swingBits = 0x4c;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            data->countdown = 7;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            if ((g_randomSeed & 0x1f) == 0) {
                PlaySoundAt(SOUND_FRONGEL_CRY, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
            }
            break;
        case 2:
            self->phase++;
            self->animation = 1;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            if ((g_randomSeed & 1) == 0) {
                if (data->countdown != 0) {
                    self->animation = 0;
                    self->phase = 1;
                    data->countdown--;
                } else {
                    data->countdown = 7;
                }
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->phase++;
        case 4:
            PlaySoundAt(SOUND_FRONGEL_JUMP, &self->position.coordinates);
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 512);
            self->velocity.z = -512;
            self->velocity.y = -512;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->phase++;
            self->animation = 2;
            break;
        case 5:
            landed = Frongel_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->phase++;
                self->animation = 3;
            }
            break;
        case 6:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase = 2;
            }
    }
    player = &g_player;
    if ((((signed char)player->airborne != 0) &&
         (((player->action == 7 || (player->action == 8)) || (player->action == 9)))) &&
        (playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates),
         playerDistance < 512)) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F9304 */
uint32_t Frongel_TakeDamage(Actor *self)
{
    uint32_t hit;
    FrongelData *data = FRONGEL_DATA(self);
    int damage;
    int rawDamage;
    Unit *unit;
    uint8_t *variant = &self->variant;
    hit = data->hit.flags;
    if ((((*variant & 0x10) != 0) && (data->glow != 0)) && ((hit & HIT_WATER) != 0)) {
        uintptr_t unitPool = (uintptr_t)g_units;
        *variant &= 0xef;
        unit = (Unit *)(unitPool + ((uint32_t)data->glow - 0xa0U) * sizeof(Unit));
        unit->spawn.settings.spawnSetting = 0;
    }
    rawDamage = hit & HIT_DAMAGE;
    if (rawDamage != 0) {
        damage = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damage = rawDamage;
        }
        if (AddEntityLife(self, -damage) != 0) {
            if ((signed char)self->airborne != 0) {
                self->step = 11;
            } else {
                self->step = 10;
            }
            ENTITY_RESET_PHASE(self);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800F5D78 */
void Frongel_MandaRuins_RunStep(Actor *self)
{
    int leftFloor;
    uint32_t lifted;
    FrongelData *data = FRONGEL_DATA(self);
    self->tint = data->glow >> 1 | 0x4200;
    if ((data->behaviorFlags & FRONGEL_IGNORES_HITS) == 0) {
        Frongel_MandaRuins_TakeDamage(self);
    }
    g_frongelMandaRuinsSteps[self->step](self);
    leftFloor = Frongel_MoveWithCollision(self);
    if ((leftFloor != 0) && (self->airborne = 1, (data->behaviorFlags & FRONGEL_NO_FALL) == 0)) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    if (0 <= self->life) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            ENTITY_START_STATE(self, 2);
            data->behaviorFlags |= FRONGEL_NO_HIT_SPHERE;
        }
    }
}

/* 0x800F5E5C */
void Frongel_MandaRuins_StopMoving(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    Frongel_MandaRuins_HaltWithMotion0(self);
    data->behaviorFlags = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F5E9C */
void Frongel_MandaRuins_HaltWithMotion0(Actor *self)
{
    self->animation = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800F007C */
void Frongel_Variant1_HaltWithMotion0(Actor *self)
{
    self->animation = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800F68F4 */
void Frongel_MandaRuins_FallToFloor(Actor *self)
{
    int landed;
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0x4c;
            self->phase = 1;
            self->animation = 0;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F6980 */
void Frongel_MandaRuins_WaitWhileSignaled(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    if (self->phase == 0) {
        data->behaviorFlags = 0;
        data->waitingData.waiting = 1;
        self->animation = 8;
        ENTITY_START_PHASE(self, 1);
        data->waitTimer = 900;
    }
    data->waitTimer--;
    if (((data->movement.signals.mode & 1) == 0) || (data->waitTimer == 0)) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
        data->waitingData.waiting = 0;
    }
}

/* 0x800F6E24 */
void Frongel_MandaRuins_Carried(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    FrongelData *data = FRONGEL_DATA(self);
    if (self->phase == 0) {
        data->behaviorFlags = 0x41;
        self->phase = 1;
        self->animation = 8;
        self->rotation.roll = 0;
        ResetScale(self);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -24, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->behaviorFlags &= ~FRONGEL_NO_HIT_SPHERE;
        data->swingHeight = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->behaviorFlags |= FRONGEL_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = 768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->swingHeight;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Frongel_MandaRuins_FallAfterThrow(self);
    }
}

/* 0x800F7538 */
uint32_t Frongel_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    FrongelData *data = FRONGEL_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= 2;
        }
        if ((data->behaviorFlags & FRONGEL_BOUNCES) != 0) {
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
                data->contact |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= 2;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (16 < result - self->position.components.y.parts.units) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->behaviorFlags & FRONGEL_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800F600C */
void Frongel_MandaRuins_HopTowardPlayer(Actor *self)
{
    uint32_t randomTurn;
    int landed;
    uint32_t playerHeading;
    int playerDistance;
    Player *player;
    FrongelData *data = FRONGEL_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            data->behaviorFlags = 0x4c;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            data->countdown = 5;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            if ((g_randomSeed & 0x1f) == 0) {
                PlaySoundAt(SOUND_FRONGEL_CRY, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
            }
            break;
        case 2:
            self->animation = 1;
            self->phase++;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            if ((g_randomSeed & 1) == 0) {
                if (data->countdown != 0) {
                    self->animation = 0;
                    self->phase = 1;
                    data->countdown--;
                } else {
                    data->countdown = 5;
                }
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->phase++;
        case 4:
            PlaySoundAt(SOUND_FRONGEL_HOP, &self->position.coordinates);
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            randomTurn = g_randomSeed & 0x7f;
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (int)playerHeading - randomTurn,
                             self->spawn.settings.spawnSetting3 + 512);
            self->velocity.z = -384;
            self->velocity.y = -(320 + randomTurn);
            self->acceleration.y = 64;
            self->airborne = 1;
            self->phase++;
            self->animation = 2;
            break;
        case 5:
            landed = Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->phase++;
                self->animation = 3;
            }
            break;
        case 6:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase = 2;
            }
    }
    player = &g_player;
    if (((signed char)player->airborne != 0) &&
        ((((player->action == 7 || (player->action == 8)) || (player->action == 9)) &&
          ((playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates),
            playerDistance < 1024 && ((signed char)self->airborne == 0)))))) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    if ((((data->movement.signals.mode & 4) != 0) || ((data->movement.signals.signalBits & 1) != 0)) &&
        ((signed char)self->airborne == 0)) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F6494 */
void Frongel_MandaRuins_RollTowardPlayer(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    Player *player;
    int targetHeading;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->behaviorFlags = 100;
        self->velocity.z = -640;
        self->velocity.y = 0;
        self->acceleration.y = 0;
        data->rollLeft = 0;
        self->animation = 5;
        self->phase++;
    }
    if ((g_frameCounter & 7) == 0) {
        PlaySoundAt(SOUND_FRONGEL_ROLL, &self->position.coordinates);
    }
    player = &g_player;
    if ((signed char)player->airborne != 0 && (player->action == 7 || player->action == 8 || player->action == 9)) {
        targetHeading = GetHeadingTo(&g_actors[(signed char)self->spawn.settings.spawnSetting].position.coordinates,
                                     &self->position.coordinates);
        TurnEntityToward((struct EntityBody *)self, targetHeading, self->spawn.settings.spawnSetting3 >> 3);
    } else {
        targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        TurnEntityToward((struct EntityBody *)self, targetHeading, (self->spawn.settings.spawnSetting3 >> 3) + 32);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if ((signed char)data->rollLeft != 0) {
        self->rotation.roll -= 64;
        if (self->rotation.roll < -128) {
            data->rollLeft = 0;
            self->rotation.roll = -128;
        }
    } else {
        self->rotation.roll += 64;
        if (self->rotation.roll > 128) {
            data->rollLeft = 1;
            self->rotation.roll = 128;
        }
    }
    if ((data->movement.signals.mode & 1) == 0) {
        self->rotation.roll = 0;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F7BF4 */
void Frongel_Variant1_RunStep(Actor *self)
{
    int leftFloor;
    uint32_t lifted;
    FrongelData *data = FRONGEL_DATA(self);
    Frongel_Variant1_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->swingBits & FRONGEL_IGNORES_HITS) == 0) {
        Frongel_TakeDamage(self);
    }
    g_frongelVariant1Steps[self->step](self);
    leftFloor = Frongel_Variant1_MoveWithCollision(self);
    if ((leftFloor != 0) && (self->airborne = 1, (data->swingBits & FRONGEL_NO_FALL) == 0)) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    if (0 <= self->life) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            ENTITY_START_STATE(self, 2);
            data->swingBits |= FRONGEL_NO_HIT_SPHERE;
        }
    }
}

/* 0x800F7D24 */
void Frongel_Variant1_ChooseStartStep(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    Frongel_Variant1_HaltWithMotion0(self);
    data->swingBits = 0;
    switch (self->variant & 0xf) {
        case 0:
            self->step = 9;
            break;
        case 1:
            self->step = 1;
            break;
        case 2:
            self->step = 5;
            break;
    }
    ENTITY_RESET_PHASE(self);
}

/* 0x800F8970 */
void Frongel_Variant1_PauseBeforeLeap(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    if (self->phase == 0) {
        data->swingBits = 8;
        self->animation = 8;
        ENTITY_START_PHASE(self, 1);
        data->timer = 8;
    }
    data->timer--;
    if (data->timer == 0) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F8FFC */
void Frongel_Variant1_RunCarriedStep(Actor *self)
{
    if (self->step != 0) {
        Frongel_Variant1_ReadCollisionFlags(self);
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_frongelVariant1CarriedSteps[self->step](self);
}

/* 0x800F90B4 */
void Frongel_Carried(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    FrongelData *data = FRONGEL_DATA(self);
    if (self->phase == 0) {
        data->swingBits = 0x41;
        self->phase = 1;
        self->animation = 8;
        ResetScale(self);
        if ((self->variant & 0x20) != 0) {
            g_actors[(signed char)self->spawn.settings.spawnSetting4].spawn.settings.spawnSetting3 = 1;
        }
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -24, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->swingBits &= ~FRONGEL_NO_HIT_SPHERE;
        data->bounceHeading = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->swingBits |= FRONGEL_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = 768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->bounceHeading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Frongel_FallAfterThrow(self);
    }
}

/* 0x800F99F0 */
uint32_t Frongel_Variant1_ReadCollisionFlags(Actor *self)
{
    uint32_t collision;
    FrongelData *data = FRONGEL_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->moveEvents |= 1;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->moveEvents |= 2;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            data->moveEvents |= 4;
        }
    }
    return 0;
}

/* 0x800F7EE8 */
void Frongel_Variant1_HopAlongPath(Actor *self)
{
    EntityPosition *selfPosition;
    Player *player;
    int limit;
    uint32_t landed;
    int swing;
    int headingDelta;
    int playerDistance;
    uint32_t playerHeading;
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            data->swingBits = 0xc;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            NEXT_RANDOM2();
            if ((g_randomSeed & 0x1f) == 0) {
                PlaySoundAt(SOUND_FRONGEL_CRY, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
            }
            break;
        case 2:
            self->phase++;
            self->animation = 1;
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->phase++;
        case 4:
            selfPosition = &self->position.coordinates;
            PlaySoundAt(SOUND_FRONGEL_HOP, selfPosition);
            playerHeading = GetHeadingTo(&g_player.position.coordinates, selfPosition);
            headingDelta = (self->rotation.heading & ANGLE_MASK) - ((uint32_t)playerHeading & ANGLE_MASK);
            if (ANGLE_360 < headingDelta + 2048U) {
                headingDelta = (-headingDelta ^ 0xfffU) + 1;
            }
            playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
            swing = (short)g_sinTable64[headingDelta >> 6 & 0x3f] * playerDistance >> 12;
            if (swing > 0) {
                limit = data->movement.swing.swingTo - data->movement.swing.swingFrom;
                if (swing > limit) {
                    data->movement.swing.swingFrom += limit;
                    swing = limit;
                } else
                    data->movement.swing.swingFrom += swing;
            } else if (swing < 0) {
                limit = -(data->movement.swing.swingTo + data->movement.swing.swingFrom);
                if (swing < limit) {
                    data->movement.swing.swingFrom += limit;
                    swing = limit;
                } else
                    data->movement.swing.swingFrom += swing;
            }
            swing = swing / 6;
            headingDelta = (uint32_t)(self->rotation.heading + ANGLE_90) >> 6 & 0x3f;
            data->swingOffset = ((int)g_sinTable64[headingDelta] * swing >> 12);
            data->waitTimer = ((int)g_cosTable64[headingDelta] * swing >> 12);
            self->velocity.z = -512;
            self->velocity.y = -192;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->phase++;
            self->animation = 2;
            break;
        case 5:
            data->swingHeight += 32;
            landed = Frongel_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->phase++;
                self->animation = 3;
            } else {
                self->position.components.x.parts.units += data->swingOffset;
                self->position.components.z.parts.units += data->waitTimer;
            }
            break;
        case 6:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 2;
                self->phase = 4;
                if (data->swingHeight > self->spawn.values.spawnValue) {
                    playerDistance = data->movement.swing.swingFrom;
                    data->movement.swing.swingFrom = -playerDistance;
                    self->step = 4;
                    self->animation = 0;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
            }
    }
    player = &g_player;
    if ((((signed char)player->airborne != 0) &&
         (((player->action == 7 || (player->action == 8)) || (player->action == 9)))) &&
        (playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates),
         playerDistance < 1024)) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F6F50 */
void Frongel_MandaRuins_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int landed;
    FrongelData *data = FRONGEL_DATA(self);
    if (self->phase == 0) {
        data->swingHeight = self->rotation.heading;
        self->phase++;
    }
    if (((data->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) && (0 <= self->life)) {
        data->hurtTimer = 0;
        self->life = 65535;
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        data->behaviorFlags |= FRONGEL_NO_HIT_SPHERE;
    }
    if (self->subPhase != 0) {
        self->rotation.heading += ANGLE_45;
    }
    landed = Frongel_MandaRuins_FallAndBounce(self, (int)data->swingHeight);
    if (landed != 0) {
        if (self->subPhase < 2) {
            self->subPhase++;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->swingHeight += ANGLE_180;
        } else {
            if (self->life >= 0) {
                ENTITY_START_STATE(self, 0x701);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Frongel_MoveWithCollision(self);
    if ((data->contact & 3) != 0) {
        data->swingHeight += ANGLE_180;
    }
}

/* 0x800F7158 */
void Frongel_MandaRuins_Explode(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short deathTimer;
    FrongelData *data = FRONGEL_DATA(self);
    Model *explosion;
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        data->waitTimer = 40;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->waitTimer = 20;
        }
        self->acceleration.y = 64;
        self->animation = 8;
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
            explosion->spawn.values.spawnValue2 = data->waitTimer;
        }
    }
    if ((data->waitTimer & 1) != 0) {
        self->tint = (uint8_t)data->glow >> 1 | 0x4200;
    }
    if (data->waitTimer < 25) {
        data->behaviorFlags |= FRONGEL_NO_LOCK_ON;
    }
    deathTimer = data->waitTimer - 1;
    data->waitTimer = deathTimer;
    if (deathTimer == 0) {
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Frongel_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F58C0 */
void UpdateFrongel_MandaRuins(Actor *self)
{
    FrongelData *data;
    int hitState;
    EntityStats *stats;
    uint32_t hitKind;
    PartPosition *partPosition;
    uint32_t noLockOn;
    int attack;
    data = FRONGEL_DATA(self);
    if (self->life >= 0 && data->movement.signals.signalBits != 0) {
        if ((data->movement.signals.signalBits & 4) != 0) {
            data->movement.signals.mode = 4;
        }
        if ((data->movement.signals.signalBits & 1) != 0) {
            self->life = self->maxLife;
            data->movement.signals.mode = 1;
        }
        if ((data->movement.signals.signalBits & 2) != 0) {
            data->movement.signals.mode = 0;
        }
    }
    data->movement.signals.signalBits = ReadAreaSignal(data->movement.signals.areaSignal, 0);
    if ((data->movement.signals.mode & 1) != 0) {
        if (++data->glow > 62) {
            data->glow = 62;
        }
    } else {
        if (--data->glow < 32) {
            data->glow = 32;
        }
    }
    if (data->hurtTimer != 0) {
        if ((uint8_t)data->movement.swing.swingFrom != 0) {
            *(uint8_t *)&data->movement.swing.swingFrom = data->movement.swing.swingFrom - 1;
        } else {
            *(uint8_t *)&data->movement.swing.swingFrom = 8;
            self->life = (uint16_t)self->life + 1;
            data->hurtTimer = (uint16_t)data->hurtTimer - 1;
        }
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_frongelMandaRuinsStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        hitState = (signed char)data->behaviorFlags;
        stats = g_entityStats[self->type];
        partPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & FRONGEL_NO_HIT_SPHERE) == 0) {
            if ((data->movement.signals.mode & 1) != 0 && (data->movement.signals.signalBits & 1) == 0) {
                noLockOn = HIT_NO_LOCK_ON;
            } else {
                noLockOn = ((hitState & FRONGEL_NO_LOCK_ON) != 0) << 19;
            }
            if (self->state != 3) {
                if ((hitState & FRONGEL_HURTS_ON_TOUCH) == 0) {
                    if ((hitState & FRONGEL_ATTACKING) == 0) {
                        attack = stats->contactDamage;
                        hitKind = HIT_BODY;
                    } else {
                        attack = stats->attackDamage;
                        hitKind = HIT_ATTACK | HIT_KNOCKDOWN;
                    }
                    hitKind |= attack;
                    AddHitSphere(&partPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0xff0000u) | 0x8014,
                                 hitKind);
                } else {
                    AddHitSphere(&partPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                                 stats->stunDamage | HIT_FROM_PLAYER);
                }
            } else {
                AddHitSphere(&partPosition->x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0xff0000u) | 0x16,
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800F76EC */
void UpdateFrongel_Variant1(Actor *self)
{
    FrongelData *data;
    int bits;
    int attack;
    EntityStats *stats;
    PartPosition *partPosition;
    uint32_t hitKind;
    uint32_t noLockOn;
    data = FRONGEL_DATA(self);
    g_frongelVariant1States[self->state](self);
    if ((self->variant & 0x20) != 0 && (signed char)self->spawn.settings.spawnSetting3 != 0) {
        if ((self->variant & 0x40) != 0) {
            if (data->waitingData.swingReversed != 0) {
                data->movement.swing.swingFrom += 112;
            } else {
                data->movement.swing.swingFrom -= 112;
            }
            data->movement.swing.swingTo += 128;
        }
        self->variant &= 0xdf;
    }
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    bits = (signed char)data->swingBits;
    stats = g_entityStats[self->type];
    partPosition = GetModelPartPosition(self, 0);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((bits & FRONGEL_NO_HIT_SPHERE) == 0) {
        noLockOn = (uint32_t)((bits & FRONGEL_NO_LOCK_ON) != 0) << 19;
        if (self->state != 3) {
            if ((bits & FRONGEL_HURTS_ON_TOUCH) == 0) {
                if ((bits & FRONGEL_ATTACKING) == 0) {
                    hitKind = HIT_BODY;
                    attack = stats->contactDamage;
                } else {
                    hitKind = HIT_ATTACK | HIT_KNOCKDOWN;
                    attack = stats->attackDamage;
                }
                if ((self->variant & 0x10) != 0) {
                    hitKind |= HIT_FIRE;
                }
                AddHitSphere(&partPosition->x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0xff0000u) | 0x16,
                             hitKind | attack);
            } else {
                AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | 0x200016,
                             stats->stunDamage | HIT_FROM_PLAYER);
            }
        } else {
            AddHitSphere(&partPosition->x, &data->hit,
                         (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0xff0000u) | 0x16, HIT_TOUCH);
        }
    }
    if (ACTOR_STATE_DATA(self)->state.stateAndStep != 2) {
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800F8DC8 */
void Frongel_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int landed;
    FrongelData *data = FRONGEL_DATA(self);
    if (self->phase == 0) {
        data->bounceHeading = self->rotation.heading;
        self->phase++;
    }
    if (((data->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) && (0 <= self->life)) {
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        self->life = 65535;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        data->swingBits |= FRONGEL_NO_HIT_SPHERE;
    }
    if (self->subPhase != 0) {
        self->rotation.heading += ANGLE_45;
    }
    landed = Frongel_FallAndBounce(self, (int)data->bounceHeading);
    if (landed != 0) {
        if (self->subPhase < 2) {
            self->subPhase++;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->bounceHeading += ANGLE_180;
        } else {
            if (self->life >= 0) {
                ENTITY_START_STATE(self, 0x701);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Frongel_Variant1_MoveWithCollision(self);
    if ((data->moveEvents & 3) != 0) {
        data->bounceHeading += ANGLE_180;
    }
}

/* 0x800F08D4 */
void Frongel_Variant1_BlockPlayerSideways(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    EntityPosition *selfPosition;
    int headingDelta;
    short side;
    short forward;
    int playerDistance;
    if (self->phase == 0) {
        data->swingBits = 0;
        self->animation = 0;
        self->phase++;
        self->velocity.z = 0;
        headingDelta = (uint32_t)(self->rotation.heading + ANGLE_90) >> 6 & 0x3f;
        self->velocity.y = 0;
        self->acceleration.y = 0;
        data->swingOffset = (g_sinTable64[headingDelta] << 4) >> 12;
        data->waitTimer = (g_cosTable64[headingDelta] << 4) >> 12;
    }
    selfPosition = &self->position.coordinates;
    headingDelta = (self->rotation.heading & ANGLE_MASK) -
                   (GetHeadingTo(&g_player.position.coordinates, selfPosition) & ANGLE_MASK);
    if (ANGLE_360 < headingDelta + 2048U) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    if (headingDelta + 1024U < ANGLE_180) {
        if ((signed char)g_player.airborne != 0 &&
            (g_player.action == 7 || g_player.action == 8 || g_player.action == 9)) {
            headingDelta = headingDelta >> 6 & 0x3f;
            playerDistance = GetDistanceXZ(&g_player.position.coordinates, selfPosition);
            side = playerDistance * g_sinTable64[headingDelta] >> 12;
            forward = playerDistance * g_cosTable64[headingDelta] >> 12;
            if (side <= 144) {
                if (side >= -144) {
                    if (forward <= 1024) {
                        if (forward >= 0) {
                            self->step = 3;
                            ENTITY_RESET_PHASE(self);
                        }
                    }
                }
            }
        } else if (headingDelta > 32) {
            if (data->movement.swing.swingFrom < data->movement.swing.swingTo) {
                data->movement.swing.swingFrom += 16;
                self->position.components.x.parts.units += data->swingOffset;
                self->position.components.z.parts.units += data->waitTimer;
            }
        } else if (headingDelta < -32 && -data->movement.swing.swingTo < data->movement.swing.swingFrom) {
            data->movement.swing.swingFrom -= 16;
            self->position.components.x.parts.units -= data->swingOffset;
            self->position.components.z.parts.units -= data->waitTimer;
        }
    } else if (GetDistanceXZ(&g_player.position.coordinates, selfPosition) < 3584) {
        data->movement.swing.swingFrom *= -1;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F74BC */
void Frongel_Variant1_Init(Actor *self)
{
    FrongelData *data;
    EntityStats *stats;
    Actor *spawnedActor;
    Unit *spawnedUnit;
    int life;
    int angleIndex;
    uint8_t modelVariant;
    modelVariant = 0;
    data = FRONGEL_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    if (self->variant & 0x10) {
        modelVariant = 1;
    }
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_frongelVariant1CollisionShape;
    self->extraCollisionShapes = g_frongelVariant1ExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->movement.swing.swingFrom = 0;
    data->glow = 0;
    if (modelVariant != 0 && (spawnedUnit = CreateStageUnit()) != 0) {
        spawnedUnit->flags = 1;
        spawnedUnit->type = 0x10;
        spawnedUnit->variant = 1;
        spawnedUnit->spawnFlags |= 2;
        spawnedUnit->spawn.settings.spawnSetting = self->index;
        spawnedUnit->spawn.settings.spawnSetting2 = 0;
        spawnedUnit->position.x = 0;
        spawnedUnit->position.y = -80;
        spawnedUnit->position.z = 0;
        spawnedUnit->spawn.values.spawnValue2 = 0x20;
        data->glow = spawnedUnit->index;
    }
    if (self->variant & 0x40) {
        if (self->variant & 0x20) {
            data->movement.swing.swingTo = 48;
        } else {
            data->movement.swing.swingTo = 176;
        }
    } else {
        data->movement.swing.swingTo = 0;
    }
    data->hurtTimer = self->rotation.heading;
    data->swingHeight = 0;
    data->waitingData.swingReversed = 0;
    if (self->variant & 0xf) {
        if (self->variant & 0x80) {
            data->waitingData.swingReversed = 1;
        } else if ((self->variant & 0x20) && (spawnedActor = CreateActor()) != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0x31;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->subtype = 1;
            spawnedActor->variant = 0x80 | self->variant;
            *(uint32_t *)&spawnedActor->rotation = *(uint32_t *)&self->rotation;
            *(uint32_t *)&spawnedActor->rotation.roll = *(uint32_t *)&self->rotation.roll;
            angleIndex = (uint32_t)(self->rotation.heading + ANGLE_90) >> 6 & 0x3f;
            spawnedActor->position.components.x.parts.units =
                ((int32_t)((uint32_t)g_sinTable64[angleIndex] << 8) >> 12) + self->position.components.x.parts.units;
            spawnedActor->position.components.z.parts.units =
                ((int32_t)((uint32_t)g_cosTable64[angleIndex] << 8) >> 12) + self->position.components.z.parts.units;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units;
            spawnedActor->spawn.spawnSettings = self->spawn.spawnSettings;
            spawnedActor->spawn.settings.spawnSetting4 = self->index - ACTOR_FIRST_INDEX;
            self->spawn.settings.spawnSetting4 = spawnedActor->index - ACTOR_FIRST_INDEX;
        }
    }
    *(short *)&self->spawn.spawnSettings = (signed char)self->spawn.settings.spawnSetting * 0x100;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F6B28 */
void Frongel_MandaRuins_KnockedBack(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->behaviorFlags = 0x4e;
            self->animation = 7;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 256);
            self->acceleration.y = 64;
            self->rotation.heading = data->swingHeight + ANGLE_180;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->animation = 8;
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F5C20 */
void Frongel_MandaRuins_Init(Actor *self)
{
    FrongelData *data;
    EntityStats *stats;
    int life;
    data = FRONGEL_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    self->collisionShape = &g_frongelCollisionShape;
    self->spawn.settings.spawnSetting -= ACTOR_FIRST_INDEX;
    self->extraCollisionShapes = g_frongelExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->spawn.settings.spawnSetting3 = (uint8_t)(0xff / ((signed char)self->spawn.settings.spawnSetting2 + 1));
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->movement.signals.areaSignal = (uint8_t)FindAreaSignal(0x20, 0x24, 0);
    data->movement.signals.mode = 0;
    data->countdown = 0;
    data->hurtTimer = 0;
    data->glow = 32;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F8FCC */
void Frongel_Variant1_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *explosion;
    FrongelData *data = FRONGEL_DATA(self);
    Frongel_Variant1_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_FLASH;
    self->wasAirborne = (signed char)self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->timer = 40;
        } else {
            data->timer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 8;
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
            explosion->spawn.values.spawnValue2 = data->timer;
        }
        if ((self->variant & 0x20) != 0) {
            g_actors[(signed char)self->spawn.settings.spawnSetting4].spawn.settings.spawnSetting3 = 1;
        }
    }
    if ((data->timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->timer < 25) {
        data->swingBits |= FRONGEL_NO_LOCK_ON;
    }
    if (--data->timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Frongel_Variant1_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x80105144 */
CollisionShape g_frongelCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x80107D80 */
CollisionShape g_frongelVariant1CollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800F6C50 */
void Frongel_MandaRuins_KnockedOutOfAir(Actor *self)
{
    int landed;
    FrongelData *data = FRONGEL_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->behaviorFlags = 0x4e;
            self->animation = 9;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 384);
            self->acceleration.y = 64;
            self->rotation.heading = data->swingHeight + ANGLE_180;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 8;
                self->phase++;
            }
            break;
    }
    landed = Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            return;
        }
        self->airborne = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        if (self->life < 0) {
            ENTITY_START_STATE(self, 3);
            return;
        }
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F8D6C */
void Frongel_Variant1_KnockedBack(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->swingBits = 0x4e;
            self->animation = 7;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 256);
            self->airborne = 1;
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            Frongel_FallAndBounce(self, (int)self->rotation.heading);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->animation = 8;
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F8E84 */
void Frongel_Variant1_KnockedOutOfAir(Actor *self)
{
    int landed;
    FrongelData *data = FRONGEL_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->swingBits = 0x4e;
            self->animation = 9;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 384);
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            self->airborne = 1;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 8;
                self->phase++;
            }
            break;
    }
    landed = Frongel_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            return;
        }
        self->airborne = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        if (self->life < 0) {
            ENTITY_START_STATE(self, 3);
            return;
        }
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F9840 */
uint32_t Frongel_Variant1_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    FrongelData *data = FRONGEL_DATA(self);
    data->moveEvents = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->moveEvents |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->moveEvents |= 2;
        }
        if ((data->swingBits & FRONGEL_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->moveEvents |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->moveEvents |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->moveEvents |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (16 < result - self->position.components.y.parts.units) {
            data->moveEvents |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
    }
    if (((data->swingBits & FRONGEL_BOUNCES) == 0) && ((collision & COLLISION_FLOOR) != 0)) {
        data->moveEvents |= 4;
    }
    return 0;
}
