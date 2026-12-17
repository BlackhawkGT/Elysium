#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "life_and_energy.h"
#include "main_tables.h"
#include "wolfon.h"
#include "angles.h"
#include "wolfon_lunge.h"
#include "sound_names.h"
#include "wolfon_states.h"

/* 0x800EBA90 */
void Wolfon_LeapAsideAndCircle(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    switch (self->subPhase) {
        case 0:
            if (ShortestAngleDelta12(self->rotation.heading,
                                     GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates)) > 0) {
                data->leapSide = 0;
                self->rotation.heading -= ANGLE_90;
            } else {
                data->leapSide = 1;
                self->rotation.heading += ANGLE_90;
            }
            self->velocity.x = 0;
            self->velocity.y = -640;
            self->velocity.z = -1024;
            self->acceleration.y = 256;
            self->subPhase++;
            data->sequenceStep = 0;
            return;
        case 1:
            if (Wolfon_RunMoveSequence(self, 0) != 0) {
                ShortestAngleDelta12(self->rotation.heading,
                                     GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
                if (data->leapSide != 0) {
                    self->animation = 9;
                } else {
                    self->animation = 6;
                }
                self->velocity.z = -1024;
                self->subPhase++;
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (data->leapSide != 0) {
                self->rotation.heading -= 32;
            } else {
                self->rotation.heading += 32;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (data->leapSide != 0) {
                    self->animation = 7;
                } else {
                    self->animation = 10;
                }
                data->timer = 120;
                data->lungeTimer = 300;
                self->subPhase++;
                return;
            }
            break;
        case 3:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (data->leapSide != 0) {
                self->rotation.heading -= 32;
            } else {
                self->rotation.heading += 32;
            }
            if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                if (data->playerDistance <= 2048) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                    data->timer = 0;
                    data->lungeTimer = 0;
                }
                data->lungeTimer--;
                if (data->lungeTimer == 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                    data->timer = 0;
                    data->lungeTimer = 0;
                    return;
                }
            } else {
                data->timer--;
                if (data->timer == 0) {
                    self->subPhase++;
                    return;
                }
            }
            break;
        case 4:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (data->leapSide != 0) {
                self->rotation.heading -= 8;
            } else {
                self->rotation.heading += 8;
            }
            if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                data->timer = 120;
                data->lungeTimer = 300;
                self->subPhase = 3;
            }
    }
}

/* 0x800EEE34 */
int Wolfon_ApplyDamage(Actor *self)
{
    int damage;
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            if ((data->status & 1) == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                data->status |= 1;
                return -1;
            }
        } else if (damage >= g_entityStats[self->type][self->statsRow].stunDamage) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            data->savedHeading = data->hitHeading;
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            return 0;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    return 0;
}

#include "struct_copies.h"
#include "entity_stats.h"

/* 0x800EC5FC */
void Wolfon_SetHitCapsules(Actor *self)
{
    /* The last byte of the Wolfon's data turns off contact hits. */
    EntityStats *stats;
    WolfonData *data;
    ResidualVector frontPoint;
    ResidualVector backPoint;
    uint32_t immuneClasses;
    uint32_t extraFlags;
    uint32_t hitKind;
    short attack;
    stats = g_entityStats[self->type] + self->statsRow;
    data = WOLFON_DATA(self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if (data->defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        immuneClasses = 0x80000000;
        attack = stats->contactDamage;
        extraFlags = HIT_COMPARE_STRENGTH;
    } else {
        hitKind = HIT_TOUCH;
        immuneClasses = 0xff000000;
        attack = 0;
        extraFlags = 0;
    }
    frontPoint = MakeHeadingVectorXZ(self->rotation.heading, 64);
    frontPoint.x += self->position.components.x.parts.units;
    frontPoint.y = self->position.components.y.parts.units - 64;
    frontPoint.z += self->position.components.z.parts.units;
    backPoint = MakeHeadingVectorXZ(self->rotation.heading, -64);
    backPoint.x += self->position.components.x.parts.units;
    backPoint.y = self->position.components.y.parts.units - 64;
    backPoint.z += self->position.components.z.parts.units;
    AddHitCapsule(&frontPoint.x, 16, &backPoint.x, 16, &data->hit,
                  (((uint32_t)self->index << 24) | ((extraFlags | HIT_CLASS_ENEMY) & 0x00ffffffu)) |
                      ((((uint32_t)stats->hitStrength << 9) | 0x9000u) & 0x0001ffffu),
                  attack | (immuneClasses | hitKind));
}

/* 0x800EECB8 */
void Wolfon_UpdateHitCapsules(Actor *self)
{
    EntityStats *stats;
    WolfonSaulKadaData *data;
    ResidualVector frontPoint;
    ResidualVector backPoint;
    uint32_t immuneClasses;
    uint32_t hitKind;
    uint32_t extraFlags;
    short attack;
    stats = g_entityStats[self->type] + self->statsRow;
    data = WOLFON_SAUL_KADA_DATA(self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if (data->defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        immuneClasses = 0x80000000;
        attack = stats->contactDamage;
        extraFlags = HIT_COMPARE_STRENGTH;
    } else {
        hitKind = HIT_TOUCH;
        immuneClasses = 0xff000000;
        attack = 0;
        extraFlags = 0;
    }
    frontPoint = MakeHeadingVectorXZ(self->rotation.heading, 64);
    frontPoint.x += self->position.components.x.parts.units;
    frontPoint.y = self->position.components.y.parts.units - 96;
    frontPoint.z += self->position.components.z.parts.units;
    backPoint = MakeHeadingVectorXZ(self->rotation.heading, -64);
    backPoint.x += self->position.components.x.parts.units;
    backPoint.y = self->position.components.y.parts.units - 96;
    backPoint.z += self->position.components.z.parts.units;
    AddHitCapsule(&frontPoint.x, 12, &backPoint.x, 12, &data->hit,
                  ((uint32_t)self->index << 24) | ((extraFlags | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x9000u,
                  attack | (immuneClasses | hitKind));
}
