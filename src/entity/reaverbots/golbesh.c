#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_sight_checks.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "giwan_controller_steps.h"
#include "giwan_kuruguru.h"
#include "golbesh_controllers.h"
#include "golbesh_debris.h"
#include "golbesh_horokko.h"
#include "golbesh_steps.h"
#include "hit_record.h"
#include "horokko_contacts.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "main_resource_table_flags.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_helpers.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

typedef union RotationOutput {
    LongVector vector;
    struct {
        uint16_t x, xHigh;
        uint16_t y, yHigh;
        uint16_t z, zHigh;
        uint16_t pad, padHigh;
    } halves;
} RotationOutput;

void Golbesh_PickAnimation(Actor *self);

extern ActorFunc g_golbeshAttackPhases[];

/* 0x800EB0DC */
void Golbesh_TurnAndCheckPlayer(Actor *self)
{
    if (self->phase == 0) {
        self->animation = 14;
        ENTITY_START_PHASE(self, 1);
        self->rotation.heading -= ANGLE_90;
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Golbesh_CheckPlayerInRange(self);
    }
}

/* 0x800EB960 */
void Golbesh_CheckPlayerInRange(Actor *self)
{
    int outOfRange;
    outOfRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 192, 900);
    if (outOfRange == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EAE20 */
void Golbesh_LandAndRecoverFromHit(Actor *self)
{
    uint32_t landed;
    switch (self->phase) {
        case 0:
            landed = Golbesh_MoveInArcAndBounce(self, self->moveHeading);
            if (landed != 0) {
                self->airborne = 0;
                self->animation++;
                GOLBESH_DATA(self)->canTurn = 1;
                ENTITY_START_PHASE(self, 1);
            }
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation++;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                Golbesh_CheckPlayerInRange(self);
                return;
            }
            break;
    }
}

/* 0x800EAD0C */
void Golbesh_KnockedBackward(Actor *self)
{
    self->animation = 13;
    self->velocity.x = 0;
    self->velocity.y = -256;
    self->velocity.z = 384;
    self->acceleration.y = 64;
    self->moveHeading = self->rotation.heading;
    self->airborne = 1;
    Golbesh_SetLowModeBits(self, 3);
    GOLBESH_DATA(self)->canTurn = 0;
    Golbesh_ClearMode(self);
    PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    self->step = 13;
    ENTITY_RESET_PHASE(self);
    Golbesh_LandAndRecoverFromHit(self);
}

/* 0x800EA98C */
void Golbesh_LowerGuard(Actor *self)
{
    if (self->phase == 0) {
        self->animation = 7;
        Golbesh_SetLowModeBits(self, 0);
        GOLBESH_DATA(self)->canTurn = 1;
        Golbesh_ClearMode(self);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Golbesh_CheckPlayerInRange(self);
    }
}

/* 0x800EAC8C */
void Golbesh_FlinchFromHit(Actor *self)
{
    if (self->phase == 0) {
        self->animation = 9;
        Golbesh_SetLowModeBits(self, 3);
        GOLBESH_DATA(self)->canTurn = 1;
        Golbesh_ClearMode(self);
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Golbesh_CheckPlayerInRange(self);
    }
}

/* 0x800EB578 */
void Golbesh_LandAfterDefeatHit(Actor *self)
{
    int landed;
    if (self->phase == 0) {
        landed = Golbesh_MoveInArcAndBounce(self, (int)self->moveHeading);
        if (landed != 0) {
            self->airborne = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation++;
            return;
        }
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EB7B0 */
uint32_t Golbesh_MoveInArcAndBounce(Actor *self, uint32_t heading)
{
    if ((GOLBESH_DATA(self)->bounce & 2) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 2);
        self->velocity.z = self->velocity.z >> 2;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EB840 */
int Golbesh_CheckOutOfRange(Actor *self)
{
    int result;
    result = 0;
    if ((CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 192, 1800) & 1) != 0) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
        result = 1;
    }
    if ((CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 1800) & 2) != 0) {
        self->step = 9;
        ENTITY_RESET_PHASE(self);
        result++;
    }
    return result;
}

/* 0x800EBC04 */
void Golbesh_ClearMode(Actor *self)
{
    GOLBESH_DATA(self)->mode &= 0xcf;
}

/* 0x800EBF28 */
SceneObject *Golbesh_SpawnFlameSpray(Actor *self, int extraPitch, int extraHeading, int alternate)
{
    PartPosition *muzzlePosition;
    SceneObject *shot;
    LongVector toMuzzle;
    RotateVectorY(&toMuzzle, self->rotation.heading, 0, 0, -1408);
    muzzlePosition = GetModelPartPosition(self, 1);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 5;
        shot->spawnFlags |= 2;
        shot->position.components.x.parts.units = (short)(toMuzzle.x >> 16) + muzzlePosition->x;
        shot->position.components.y.parts.units = muzzlePosition->y + 16;
        shot->position.components.z.parts.units = (short)(toMuzzle.z >> 16) + muzzlePosition->z;
        shot->rotation.pitch = 0;
        shot->rotation.heading = self->rotation.heading + extraHeading;
        shot->rotation.roll = self->rotation.roll;
        shot->spawn.values.spawnValue = g_entityStats[self->type][self->statsRow].attackDamage;
        shot->spawn.settings.spawnSetting3 = alternate;
        shot->spawn.settings.spawnSetting4 = 0xf;
        shot->velocity.z = -512;
        shot->sizeGrowthData.sizeGrowth = 6;
        shot->moveHeading = 48;
    }
    return shot;
}

/* 0x800E9FF8 */
void Golbesh_ChooseMoveBySight(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    EntityBody *player = (EntityBody *)&g_player;
    int outOfRange;
    if (self->phase == 0) {
        Golbesh_PickAnimation(self);
        ENTITY_RESET_PHASE(self);
        Golbesh_SetLowModeBits(self, 0);
        data->canTurn = 1;
    }
    outOfRange = CheckOutsideViewOrRange((struct EntityBody *)self, player, 192, 900);
    if (outOfRange == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if (outOfRange < 1000) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    Golbesh_RaiseGuardIfShotAt(self);
    Golbesh_CheckOutOfRange(self);
}

/* 0x800EAFDC */
void Golbesh_FallOffLedge(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    uint8_t phase;
    int landed;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 22;
            self->velocity.x = 0;
            self->velocity.y = 64;
            self->velocity.z = 0;
            self->moveHeading = self->rotation.heading;
            self->airborne = 1;
            Golbesh_SetLowModeBits(self, 2);
            data->canTurn = 0;
            Golbesh_ClearMode(self);
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = Golbesh_MoveInArcAndBounce(self, (int)self->moveHeading);
            if (landed != 0) {
                self->airborne = 0;
                self->animation++;
                data->canTurn = 1;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            Golbesh_CheckPlayerInRange(self);
            break;
    }
}

/* 0x800EB284 */
void Golbesh_BounceAfterThrow(Actor *self)
{
    int landed;
    if (((HOROKKO_DATA(self)->hit.flags & HIT_BODY) != 0) && (0 <= self->life)) {
        self->life = 65535;
        self->velocity.z = -self->velocity.z;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units, self->position.components.y.parts.units,
                                 self->position.components.z.parts.units);
    }
    if (self->subPhase == 0) {
        self->rotation.pitch += 128;
        if (ANGLE_45 <= self->rotation.pitch) {
            self->rotation.pitch = ANGLE_45;
        }
        landed = Golbesh_MoveInArcAndBounce(self, (int)self->moveHeading);
        if (landed != 0) {
            MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->animation = 14;
            self->velocity.y += self->acceleration.y;
            self->rotation.heading += ANGLE_270;
            self->subPhase++;
        }
    } else {
        self->rotation.pitch -= 256;
        if (self->rotation.pitch <= 0) {
            self->rotation.pitch = 0;
        }
        landed = Golbesh_MoveInArcAndBounce(self, (int)self->moveHeading);
        if (landed != 0) {
            self->rotation.pitch = 0;
            if (self->life >= 0) {
                self->animation = 15;
                self->state = 1;
                self->step = 13;
                ENTITY_START_PHASE(self, 2);
            } else {
                ENTITY_START_STATE(self, 3);
                self->step = 3;
            }
            self->airborne = 0;
            Golbesh_SetLowModeBits(self, 0);
        }
    }
    Golbesh_MoveAndCheckLedge(self);
}

/* 0x800EC200 */
SceneObject *Golbesh_FireStatusSpray(Actor *self, int extraPitch, int extraHeading, int alternate)
{
    PartPosition *muzzlePosition;
    SceneObject *shot;
    LongVector toMuzzle;
    RotateVectorY(&toMuzzle, self->rotation.heading, 0, 0, -1408);
    muzzlePosition = GetModelPartPosition(self, 1);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 0x22;
        if (self->moveHeading != 0) {
            shot->variant = 1;
        } else {
            shot->variant = 0;
            self->moveHeading = 24;
        }
        shot->spawnFlags |= 2;
        shot->position.components.x.parts.units = (short)(toMuzzle.x >> 16) + muzzlePosition->x;
        shot->position.components.y.parts.units = muzzlePosition->y + 16;
        shot->position.components.z.parts.units = (short)(toMuzzle.z >> 16) + muzzlePosition->z;
        shot->rotation.pitch = 0;
        shot->rotation.heading = self->rotation.heading + extraHeading;
        shot->rotation.roll = self->rotation.roll;
        shot->spawn.values.spawnValue = g_entityStats[self->type][self->statsRow].attackDamage;
        shot->spawn.settings.spawnSetting3 = alternate;
        shot->spawn.settings.spawnSetting4 = 0xf;
        shot->velocity.z = -512;
        shot->sizeGrowthData.sizeGrowth = 6;
        shot->moveHeading = 48;
    }
    return shot;
}

/* 0x800EA280 */
void Golbesh_TakeFiringStance(Actor *self)
{
    uint8_t phase;
    GolbeshData *data = GOLBESH_DATA(self);
    int distance;
    uint8_t *previousAnimation = &self->previousAnimation;
    phase = self->subPhase;
    switch (phase) {
        case 0:
            if ((data->mode & 0x20) == 0) {
                self->animation = 1;
                Golbesh_SetFiringStance(self);
                self->subPhase = 1;
                break;
            }
            self->subPhase = 2;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            self->subPhase = 2;
            break;
        case 2:
            self->animation = 3;
            *previousAnimation = 0xff;
            data->targetHeading = 30;
            distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
            if (distance < 800) {
                ENTITY_START_PHASE(self, 1);
                break;
            }
            ENTITY_START_PHASE(self, 2);
            break;
    }
    Golbesh_RaiseGuardIfShotAt(self);
}

/* 0x800EBC18 */
void Golbesh_SetLowModeBits(Actor *self, unsigned int value)
{
    GolbeshData *data = GOLBESH_DATA(self);
    data->mode = (data->mode & 0xf0) | value;
}

/* 0x800EB9E4 */
uint32_t Golbesh_TakeDamage(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    uint16_t *tint = (uint16_t *)&self->tint;
    uint32_t hit;
    uint32_t result;
    result = 0;
    hit = data->secondHit.flags;
    if ((hit & HIT_HEAVY) != 0) {
        return 2;
    }
    hit = data->hit.flags;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        *tint = ENTITY_TINT_FLASH;
        result = 1;
        data->targetHeading = data->hitHeading;
        if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)) != 0) {
            result = 3;
        }
    }
    return result;
}

/* 0x800E9D28 */
void Golbesh_RunStep(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    int damageResult;
    int headingDelta;
    if ((data->mode & 1) == 0) {
        damageResult = Golbesh_TakeDamage(self);
        headingDelta = ShortestAngleDelta12(self->rotation.heading, data->targetHeading);
        switch (damageResult) {
            case 1:
                if ((uint32_t)(headingDelta + ANGLE_90) >= ANGLE_180) {
                    if ((data->mode & 0x40) == 0) {
                        self->step = 10;
                    } else {
                        self->step = 11;
                    }
                } else {
                    self->step = 12;
                }
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                self->step = 14;
                ENTITY_RESET_PHASE(self);
                break;
            case 3:
                ENTITY_START_STATE(self, 3);
                if ((uint32_t)(headingDelta + ANGLE_90) >= ANGLE_180) {
                    self->step = 0;
                    Golbesh_RunDefeatStep(self);
                    return;
                }
                self->step = 1;
                Golbesh_RunDefeatStep(self);
                return;
        }
    }
    g_golbeshSteps[self->step](self);
    if (Golbesh_MoveAndCheckLedge(self) != 0) {
        switch (data->canTurn) {
            case 0:
                break;
            case 1:
                self->step = 15;
                ENTITY_RESET_PHASE(self);
        }
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        ENTITY_START_STATE(self, 2);
        GOLBESH_DATA(self)->mode |= 4;
        Golbesh_ClearMode(self);
    }
}

/* 0x800EAB60 */
void Golbesh_LookForPlayer(Actor *self)
{
    uint8_t phase;
    int outOfRange;
    GolbeshData *data = GOLBESH_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 19;
            ENTITY_START_PHASE(self, 1);
            data->loopsLeft = 2;
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
            Golbesh_ClearMode(self);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0 && (data->mode & 0x40) == 0 &&
                --data->loopsLeft == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            outOfRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 512, 1800);
            if (outOfRange == 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EA86C */
void Golbesh_GuardWhileShotAt(Actor *self)
{
    uint8_t phase;
    GolbeshData *data = GOLBESH_DATA(self);
    uint32_t outOfRange;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 6;
            self->spawn.settings.spawnSetting4 = 7;
            ENTITY_START_PHASE(self, 1);
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
        case 1:
            if ((g_player.weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) == 0) {
                ENTITY_START_PHASE(self, 2);
                data->loopsLeft = 10;
            }
            break;
        case 2:
            if ((g_player.weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) != 0) {
                ENTITY_START_PHASE(self, 1);
            }
            data->loopsLeft--;
            if (data->loopsLeft == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    outOfRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 192, 1800);
    if ((outOfRange & 1) != 0) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EB13C */
void Golbesh_RunLiftedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_golbeshLiftedSteps, step)(self);
}

/* 0x800EBBCC */
void Golbesh_SetGuardStance(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    data->mode = data->mode & 0xcf | 0x10;
}

/* 0x800EBBE8 */
void Golbesh_SetFiringStance(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    data->mode = data->mode & 0xcf | 0x20;
}

/* 0x800EA164 */
void Golbesh_StepBack(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    switch (self->phase) {
        case 0:
            if ((data->mode & 0x10) != 0) {
                self->animation = 24;
            } else {
                self->animation = 18;
            }
            data->loopsLeft = 3;
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, 64);
            if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) && --data->loopsLeft == 0) {
                Golbesh_CheckPlayerInRange(self);
            }
            break;
    }
    Golbesh_RaiseGuardIfShotAt(self);
}

/* 0x800EA6BC */
void Golbesh_LeaveFiringStance(Actor *self)
{
    if (self->subPhase == 0) {
        self->animation = 2;
        Golbesh_ClearMode(self);
        self->subPhase = 1;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Golbesh_CheckPlayerInRange(self);
    }
}

/* 0x800EAD98 */
void Golbesh_KnockedForward(Actor *self)
{
    self->animation = 10;
    self->velocity.x = 0;
    self->velocity.y = -256;
    self->velocity.z = -384;
    self->acceleration.y = 64;
    self->moveHeading = self->rotation.heading;
    self->airborne = 1;
    Golbesh_SetLowModeBits(self, 3);
    GOLBESH_DATA(self)->canTurn = 0;
    Golbesh_ClearMode(self);
    PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    self->step = 13;
    ENTITY_RESET_PHASE(self);
    Golbesh_LandAndRecoverFromHit(self);
}

/* 0x800EB410 */
void Golbesh_RunDefeatStep(Actor *self)
{
    g_golbeshDefeatSteps[self->step](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        Golbesh_MoveAndCheckLedge(self);
    }
}

/* 0x800EA71C */
void Golbesh_RaiseGuard(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    switch (self->phase) {
        case 0:
            switch (data->mode & 0x30) {
                case 0:
                    Golbesh_SetGuardStance(self);
                    ENTITY_START_PHASE(self, 2);
                    break;
                case 0x10:
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                    break;
                case 0x20:
                    self->animation = 2;
                    ENTITY_START_PHASE(self, 1);
                    Golbesh_ClearMode(self);
                    break;
            }
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            self->animation = 6;
            Golbesh_SetGuardStance(self);
            ENTITY_START_PHASE(self, 3);
            return;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EAA00 */
void Golbesh_TurnTowardPlayer(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    uint8_t phase;
    int remainingTurn;
    int16_t heading;
    phase = self->phase;
    switch (phase) {
        case 0:
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = (short)heading;
            if ((data->mode & 0x10) != 0) {
                self->animation = 8;
            } else {
                self->animation = 16;
            }
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = (short)heading;
            remainingTurn = TurnEntityTowardNoSnap((struct EntityBody *)self, heading, 64);
            if (remainingTurn + 64U <= 128) {
                if ((data->mode & 0x10) != 0) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                } else {
                    self->animation = 2;
                    ENTITY_START_PHASE(self, 2);
                    Golbesh_ClearMode(self);
                }
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                Golbesh_CheckPlayerInRange(self);
            }
            break;
    }
    if ((data->mode & 0x10) == 0) {
        Golbesh_RaiseGuardIfShotAt(self);
    }
}

/* 0x800EBC34 */
Model *Golbesh_SpawnBouncingDebris(Actor *self, PartPosition *position)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 3;
        model->type = 5;
        model->variant = g_golbeshModelVariants[self->statsRow];
        model->spawnFlags |= 2;
        model->position.components.x.value = (int)position->x << 16;
        model->position.components.y.value = (int)position->y << 16;
        model->position.components.z.value = (int)position->z << 16;
        COPY_FACING(model->rotation, self->rotation);
        model->spawn.values.spawnValue = self->rotation.heading + ANGLE_180;
    }
    return model;
}

/* 0x800EBA60 */
uint32_t Golbesh_MoveAndCheckLedge(Actor *self)
{
    int result;
    uint32_t collision;
    EntityRotation angles;
    GolbeshData *data = GOLBESH_DATA(self);
    collision = 0;
    data->bounce = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->bounce = 1;
        }
        if ((data->mode & 2) != 0) {
            angles.pitch = 0;
            angles.heading = self->moveHeading;
            angles.roll = 0;
            result = ReflectAnglesOnCollision(&angles, collision);
            if (result != 0) {
                self->moveHeading = (uint16_t)angles.heading;
                data->bounce |= 2;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if (self->airborne == 0) {
        if (16 < result - self->position.components.y.parts.units) {
            data->bounce |= 4;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->mode & 2) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0 ||
                                    self->position.components.y.parts.units >= result)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->bounce |= 2;
    }
    return 0;
}

/* 0x800EBD04 */
void Golbesh_FireByPattern(Actor *self)
{
    int pitch;
    int heading;
    uint16_t alternate;
    switch (self->statsRow) {
        case 0:
            if (self->moveHeading != 0) {
                self->moveHeading--;
            }
            if (g_frameCounter & 1) {
                alternate = g_frameCounter & 2;
                Golbesh_FireStatusSpray(self, 0, 0, alternate != 0);
            }
            break;
        case 1:
        case 3:
            if (self->moveHeading != 0) {
                self->moveHeading--;
            }
            if (g_frameCounter % 3 != 0) {
                pitch = (NEXT_RANDOM2() & 0xff) - 128;
                heading = (NEXT_RANDOM2() & 0xff) - 128;
                alternate = g_frameCounter & 2;
                Golbesh_FireSprayShot(self, pitch, heading, alternate != 0);
            }
            break;
        case 2:
            if (self->moveHeading != 0) {
                self->moveHeading--;
            }
            if (g_frameCounter & 1) {
                alternate = g_frameCounter & 2;
                Golbesh_FireFlames(self, 0, 0, alternate != 0);
            }
            break;
        case 4:
            if (self->moveHeading != 0) {
                self->moveHeading--;
            }
            if (g_frameCounter & 1) {
                alternate = g_frameCounter & 2;
                Golbesh_FireFreezingSpray(self, 0, 0, alternate != 0);
            }
            break;
    }
}

/* 0x800E98C0 */
void UpdateGolbesh(Actor *self)
{
    GolbeshData *data;
    self->previousAnimation = self->animation;
    data = GOLBESH_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_golbeshStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        EntityStats *stats;
        int modeFlags;
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
        }
        self->spawn.settings.spawnSetting4 = 0;
        if ((signed char)self->animationEvents & 0x80) {
            PlaySoundAt(SOUND_GOLBESH_STEP, &self->position.coordinates);
        }
        modeFlags = data->mode;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        data->secondHit.x = self->previousPosition.x.parts.units;
        data->secondHit.z = self->previousPosition.z.parts.units;
        data->secondHit.flags = 0;
        stats = &g_entityStats[self->type][self->statsRow];
        {
            int flags;
            int hitRadius;
            short hitCenter[3];
            flags = 0;
            if (modeFlags & GOLBESH_STARTED) {
                flags = HIT_NO_LOCK_ON;
            }
            hitCenter[0] = self->position.components.x.parts.units;
            hitCenter[1] = self->position.components.y.parts.units - 100;
            hitCenter[2] = self->position.components.z.parts.units;
            if (self->life >= 0) {
                if (!(modeFlags & 4)) {
                    hitRadius = (modeFlags & 0x50) == 0x10 ? 32 : 80;
                    if (!(modeFlags & 8)) {
                        AddHitSphere(hitCenter, &data->hit,
                                     (uint32_t)self->index << 24 | ((flags | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                         ((stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) |
                                         hitRadius >> 2,
                                     stats->contactDamage | HIT_BODY);
                    } else {
                        AddHitSphere(
                            hitCenter, &data->hit,
                            (uint32_t)self->index << 24 |
                                ((stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x200000) &
                                 0x00ffffffu) |
                                hitRadius >> 2,
                            stats->stunDamage | HIT_FROM_PLAYER);
                    }
                    if ((modeFlags & 0x50) == 0x10) {
                        AddHitSphere(&GetModelPartPosition(self, 3)->x, &data->secondHit,
                                     (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x40001c), (HIT_ARMOR | 1));
                    }
                    if (modeFlags & GOLBESH_STARTED) {
                        flags = data->sightCheck;
                        if (!(flags & SIGHT_CHECK_STARTED)) {
                            StartSightCheckToPlayer(self, 2, GetModelPartPosition(self, 0), 0xff0010, &data->sightCheck,
                                                    4);
                        }
                        if (flags & SIGHT_CHECK_DONE) {
                            if (!(data->sightCheck & SIGHT_CHECK_BLOCKED)) {
                                data->mode &= ~GOLBESH_STARTED;
                            }
                            data->sightCheck = 0;
                        }
                    }
                }
            } else {
                AddHitSphere(hitCenter, &data->hit,
                             (uint32_t)self->index << 24 | ((flags | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x14),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 128, 256, 0);
        }
    }
}

/* 0x800EA1C0 */
SceneObject *Golbesh_FireSprayShot(Actor *self, int extraPitch, int extraHeading, int alternate)
{
    PartPosition *muzzlePosition;
    SceneObject *shot;
    LongVector toMuzzle;
    RotateVectorY(&toMuzzle, self->rotation.heading, 0, 0, -1408);
    muzzlePosition = GetModelPartPosition(self, 1);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 0x20;
        if (self->moveHeading != 0) {
            shot->variant = 1;
        } else {
            shot->variant = 0;
            self->moveHeading = 16;
        }
        shot->spawnFlags |= 2;
        shot->position.components.x.parts.units = (toMuzzle.x >> 16) + muzzlePosition->x;
        shot->position.components.y.parts.units = muzzlePosition->y + 16;
        shot->position.components.z.parts.units = (toMuzzle.z >> 16) + muzzlePosition->z;
        shot->rotation.pitch = self->rotation.pitch + extraPitch;
        shot->rotation.heading = self->rotation.heading + extraHeading;
        shot->rotation.roll = self->rotation.roll;
        *(uint16_t *)&shot->spawn.values.spawnValue = g_entityStats[self->type][self->statsRow].attackDamage;
        shot->spawn.settings.spawnSetting3 = alternate;
        shot->spawn.settings.spawnSetting4 = 0x14;
        shot->velocity.z = -288;
        shot->moveHeading = 20;
        shot->sizeGrowthData.sizeGrowth = (NEXT_RANDOM2() & 1) + 1;
    }
    return shot;
}

/* 0x800E8348 */
void Golbesh_FireAtPlayer(Actor *self)
{
    Player *player = &g_player;
    GolbeshData *data = GOLBESH_DATA(self);
    int result;
    uint32_t targetHeading;
    switch (self->subPhase) {
        case 0:
            self->animation = 3;
            self->moveHeading = 1;
            self->subPhase = 1;
        case 1:
            result = ShortestAngleDelta12(
                self->rotation.heading, GetHeadingTo(&player->position.coordinates, &self->position.coordinates) - 128);
            if (128 < result + 64U) {
                self->subPhase = 2;
            }
            NEXT_RANDOM2();
            NEXT_RANDOM2();
            break;
        case 2:
            self->animation = 16;
            self->subPhase = 3;
        case 3:
            targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) - 128;
            result = TurnEntityTowardNoSnap((struct EntityBody *)self, targetHeading, 64);
            if (result + 64U <= 128) {
                self->rotation.heading = targetHeading;
                self->subPhase = 0;
            }
    }
    Golbesh_FireByPattern(self);
    result = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (result > 800) {
        ENTITY_START_PHASE(self, 2);
    }
    if (data->targetHeading == 0) {
        if (result > 1600) {
            ENTITY_START_PHASE(self, 3);
        }
    } else {
        data->targetHeading--;
    }
    Golbesh_RaiseGuardIfShotAt(self);
}

/* 0x800EA244 */
void Golbesh_RunAttackPhase(Actor *self)
{
    g_golbeshAttackPhases[self->phase](self);
}

/* 0x800EB9A8 */
void Golbesh_PickAnimation(Actor *self)
{
    uint32_t mode = GOLBESH_DATA(self)->mode;
    self->animation = g_golbeshModeAnimations[(mode & 0x30) >> 4];
    self->spawn.settings.spawnSetting4 = g_golbeshModeStartFrames[(mode & 0x30) >> 4];
}

/* 0x800EB8D4 */
uint32_t Golbesh_RaiseGuardIfShotAt(Actor *self)
{
    Player *player = &g_player;
    int headingDelta;
    if ((GOLBESH_DATA(self)->mode & 0x40) == 0) {
        headingDelta = ShortestAngleDelta12((int)self->rotation.heading,
                                            player->rotation.heading - player->rotationOffset.heading);
        if ((ANGLE_180 <= headingDelta + 1024U) &&
            ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) != 0)) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            return 1;
        }
    }
    return 0;
}

/* 0x800E9EB4 */
void Golbesh_WaitForPlayer(Actor *self)
{
    int outOfRange;
    int distance;
    GolbeshData *data = GOLBESH_DATA(self);
    PlayerValues *player = PLAYER_DATA(&g_player);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            ENTITY_START_PHASE(self, 1);
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
            Golbesh_SetGuardStance(self);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if ((data->mode & GOLBESH_STARTED) == 0) {
                outOfRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)player, 256, 1500);
                if (outOfRange == 0) {
                    self->animation = 0;
                    ENTITY_START_PHASE(self, 3);
                }
                distance = GetDistanceXZ(&player->player.position.coordinates, &self->position.coordinates);
                if (distance < 384) {
                    self->animation = 0;
                    ENTITY_START_PHASE(self, 3);
                    return;
                }
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                Golbesh_CheckPlayerInRange(self);
                Golbesh_ClearMode(self);
            }
    }
}

/* 0x800EB470 */
void Golbesh_KnockedBackwardWhenDefeated(Actor *self)
{
    self->animation = 13;
    self->velocity.x = 0;
    self->velocity.y = -256;
    self->velocity.z = 384;
    self->acceleration.y = 64;
    self->moveHeading = self->rotation.heading;
    self->airborne = 1;
    Golbesh_SetLowModeBits(self, 3);
    Golbesh_ClearMode(self);
    PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
    self->step = 2;
    ENTITY_RESET_PHASE(self);
    Golbesh_LandAfterDefeatHit(self);
}

/* 0x800EAF00 */
void Golbesh_LoseGuardArmor(Actor *self)
{
    PartPosition *modelPartPosition;
    if (self->phase == 0) {
        self->animation = 20;
        Golbesh_SetLowModeBits(self, 1);
        GOLBESH_DATA(self)->canTurn = 1;
        Golbesh_ClearMode(self);
        GOLBESH_DATA(self)->mode |= 0x40;
        self->parts[3].display |= PART_HIDDEN;
        self->parts[11].display &= ~PART_HIDDEN;
        modelPartPosition = GetModelPartPosition(self, 3);
        Golbesh_SpawnBouncingDebris(self, modelPartPosition);
        AllocateAuxRuntimeRecord(2, modelPartPosition->x, modelPartPosition->y, modelPartPosition->z);
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Golbesh_CheckPlayerInRange(self);
    }
}

/* 0x800EBED0 */
SceneObject *Golbesh_FireFlames(Actor *self, uint32_t extraPitch, int extraHeading, int alternate)
{
    SceneObject *shot;
    shot = Golbesh_SpawnFlameSpray(self, extraPitch, extraHeading, alternate);
    if (shot != 0) {
        if (self->moveHeading != 0) {
            shot->variant = 1;
        } else {
            shot->variant = 0;
            self->moveHeading = 24;
        }
    }
    return shot;
}

/* 0x800EB4F4 */
void Golbesh_KnockedForwardWhenDefeated(Actor *self)
{
    self->animation = 10;
    self->velocity.x = 0;
    self->velocity.y = -256;
    self->velocity.z = -384;
    self->acceleration.y = 64;
    self->moveHeading = self->rotation.heading;
    self->airborne = 1;
    Golbesh_SetLowModeBits(self, 3);
    Golbesh_ClearMode(self);
    PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
    self->step = 2;
    ENTITY_RESET_PHASE(self);
    Golbesh_LandAfterDefeatHit(self);
}

/* 0x800EC360 */
SceneObject *Golbesh_FireFreezingSpray(Actor *self, uint32_t extraPitch, int extraHeading, int alternate)
{
    SceneObject *shot;
    shot = Golbesh_SpawnFlameSpray(self, extraPitch, extraHeading, alternate);
    if (shot != 0) {
        if (self->moveHeading != 0) {
            shot->variant = 0x81;
        } else {
            shot->variant = 0x80;
            self->moveHeading = 24;
        }
    }
    return shot;
}

/* 0x800EA514 */
void Golbesh_SweepFire(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    int dist;
    switch (self->subPhase) {
        case 0:
            self->animation = 16;
            self->turnSpeed = 64;
            if (self->statsRow == 1) {
                self->turnSpeed = 48;
            }
            data->loopsLeft = (uint8_t)(512 / abs(self->turnSpeed));
            self->moveHeading = 1;
            self->subPhase = 1;
        case 1:
            self->rotation.heading += self->turnSpeed;
            if (--data->loopsLeft == 0) {
                data->loopsLeft = (uint8_t)(1024 / abs(self->turnSpeed));
                self->turnSpeed = -self->turnSpeed;
            }
            break;
    }
    Golbesh_FireByPattern(self);
    dist = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (dist < 800) {
        ENTITY_START_PHASE(self, 1);
    }
    if (data->targetHeading == 0) {
        if (dist > 1600) {
            ENTITY_START_PHASE(self, 3);
            Golbesh_RaiseGuardIfShotAt(self);
            return;
        }
    } else {
        data->targetHeading--;
    }
    Golbesh_RaiseGuardIfShotAt(self);
}

/* 0x800EB5F0 */
void Golbesh_FlashAndExplode(Actor *self)
{
    PartPosition *partPosition;
    PartPosition *bodyPosition;
    Model *explosion;
    GolbeshData *data = GOLBESH_DATA(self);
    EntityStats *stats;
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->phase) {
        case 0:
            data->loopsLeft = 30;
            bodyPosition = GetModelPartPosition(self, 0);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = bodyPosition->x;
                explosion->position.components.y.parts.units = bodyPosition->y;
                explosion->position.components.z.parts.units = bodyPosition->z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x1e;
            }
            CountEnemyDefeat();
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((data->loopsLeft & 1) != 0) {
                self->tint = 0x421f;
            }
            if (--data->loopsLeft == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if ((data->mode & 0x40) == 0) {
                partPosition = GetModelPartPosition(self, 3);
                Golbesh_SpawnBouncingDebris(self, partPosition);
            }
            stats = g_entityStats[self->type] + self->statsRow;
            DropPickups(&self->position.coordinates, stats->dropTable);
            RemoveActor(self);
            return;
    }
    if ((signed char)data->loopsLeft < 15) {
        data->mode |= GOLBESH_STARTED;
    }
}

/* 0x800EB178 */
void Golbesh_Carried(Actor *self)
{
    uint16_t playerHeading;
    uint32_t release;
    RotationOutput throwVelocity;
    Player *player = &g_player;
    GOLBESH_DATA(self)->bounce = 0;
    if (self->phase == 0) {
        self->animation = 25;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -192, -512);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y;
            self->velocity.z = throwVelocity.halves.z;
            Golbesh_SetLowModeBits(self, 0xb);
        } else {
            self->velocity.y = -384;
            self->velocity.z = -256;
            Golbesh_SetLowModeBits(self, 7);
        }
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->acceleration.y = 64;
        self->rotation.pitch = -1152;
        playerHeading = player->rotation.heading;
        self->airborne = 1;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.heading = playerHeading;
        self->moveHeading = playerHeading;
        self->position.components.y.parts.units -= 96;
        Golbesh_BounceAfterThrow(self);
    }
}
