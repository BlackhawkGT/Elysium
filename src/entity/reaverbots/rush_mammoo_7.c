#include "angles.h"
#include "machine_functions.h"
#include "game_globals.h"
#include "quailbon.h"
#include "quailbon_target_cells.h"
#include "world_functions.h"
#include "actor_animation_status.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_variant4_steps.h"
#include "math_macros.h"
#include "reaverbot_functions.h"
#include "rush_mammoo_collision.h"
#include "rush_mammoo_projectiles.h"
#include "scalar_types.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"
#include "quailbon_path.h"


/* 0x800F0078 */
void Mammoo_Variant4_TurnTowardHome(Actor *self)
{
    EntityPosition destination;
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            destination.x.value = data->work.home.x << 16;
            destination.y.value = data->work.home.y << 16;
            destination.z.value = data->work.home.z << 16;
            data->work.charger.goalHeading = (short)GetHeadingTo(&destination, &self->position.coordinates);
            self->animation = 9;
            self->phase++;
            break;
        case 1:
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading,
                                            self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                self->animation = 1;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F317C */
void RushMammoo_FireBeamVolleys(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->goalHeading = data->headingToPlayer;
            data->volleysFired = 0;
            self->animation = 8;
            self->velocity.z = 0;
            self->turnSpeed = 56;
            data->status |= RUSH_MAMMOO_STUNNED;
            self->phase++;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->animation = 22;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                RushMammoo_SpawnIcefieldBeamAtPart(self);
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            data->timer++;
            if (data->timer >= 16) {
                data->volleysFired++;
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 4:
            data->timer++;
            if (data->timer >= 20) {
                if (data->volleysFired == 3) {
                    self->animation = 23;
                    self->phase++;
                } else {
                    data->goalHeading = data->headingToPlayer;
                    self->phase = 1;
                }
                return;
            }
            break;
        case 5:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~(RUSH_MAMMOO_KNOCKED_DOWN | RUSH_MAMMOO_STUNNED);
                self->animation = 0;
                self->phase++;
                return;
            }
            break;
        case 6:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F3658 */
void RushMammoo_SetHitCapsules(Actor *self, int defeated)
{
    uint32_t damage;
    RushMammooData *data;
    uint32_t hitKind;
    uint32_t immuneClasses;
    PartPosition *weakSpotStart;
    PartPosition *weakSpotEnd;
    data = (RushMammooData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->weakSpotHits->hit.x = self->previousPosition.x.parts.units;
    data->weakSpotHits->hit.z = self->previousPosition.z.parts.units;
    data->weakSpotHits->hit.flags = 0;
    if (defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        damage = g_entityStats[self->type][1].contactDamage;
        immuneClasses = 0;
    } else {
        hitKind = HIT_TOUCH;
        damage = 0;
        immuneClasses = 0xff000000;
    }
    g_workPoint.parts.z = 0;
    g_workPoint.parts.x = 0;
    g_workPoint.parts.y = -768;
    TransformPointByModelPart(self, 0, &g_workPoint, &g_hitCapsuleEnd);
    AddHitCapsule(&GetModelPartPosition(self, 0)->x, 120, &g_hitCapsuleEnd.x, 16, &data->hit,
                  (uint32_t)self->index << 24 | 0x401000, immuneClasses | hitKind | damage);
    if ((data->status & RUSH_MAMMOO_ANGRY) == 0 && defeated == 0) {
        weakSpotStart = GetModelPartPosition(self, 2);
        if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
            weakSpotEnd = weakSpotStart;
        } else {
            weakSpotEnd = GetModelPartPosition(self, 3);
        }
        AddHitCapsule(&weakSpotStart->x, 16, &weakSpotEnd->x, 16, &data->weakSpotHits->hit,
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000), immuneClasses | hitKind | damage);
    }
}

/* 0x800ED908 */
void Quailbon_MoveToPatrolCell(Actor *self)
{
    int targetZIndex;
    QuailbonData *data;
    int result;
    data = (QuailbonData *)&self->data;
    result = (signed char)self->spawn.settings.spawnSetting4;
    result *= 16;
    if ((g_quailbonGridRow1Column3 & 1) == 0) {
        result += 8;
    }
    result += (data->triedCells & 3) * 2;
    targetZIndex = result + 1;
    g_quailbonTargetCellX = ((uint8_t *)g_quailbonTargetCells)[result];
    g_quailbonTargetCellZ = ((uint8_t *)g_quailbonTargetCells)[targetZIndex];
    switch (self->phase) {
        case 0:
            data->status = 0;
            Quailbon_AccelerateAndMove(self, 0, 0, 0);
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            data->actionData.actionAndPhase = 2;
            data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
        case 1:
            result = Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow);
            if (result == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (result < 0) {
                data->triedCells++;
                return;
            }
            self->phase = 2;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                self->velocity.z = 0;
                return;
            }
            self->phase++;
        case 3:
            if (Quailbon_FindReachableTarget(self, data) != 0) {
                break;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            result = (signed char)data->cellColumn + (signed char)data->cellRow * 7;
            if (data->cellIndex != result) {
                if (g_quailbonGrid[result] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 2);
                    data->goalHeading ^= ANGLE_180;
                    data->cellIndex = result;
                    return;
                }
                result = data->goalHeading;
                if (Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow) > 0) {
                    if ((short)((data->goalHeading ^ self->rotation.heading) & 0x400) == 0) {
                        break;
                    }
                    self->phase = 4;
                    data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
                    return;
                }
                data->goalHeading = result;
                data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            {
                EntityBody *player = &g_playerEntity;
                result = GetClearGridDistance(self, self->rotation.heading, player->position.components.x.parts.units,
                                              player->position.components.z.parts.units);
            }
            if (result > 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
                data->stepTimer = result;
                return;
            }
            result = Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow);
            if (result == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (result < 0) {
                self->phase = 2;
                data->triedCells++;
                return;
            }
            self->phase = 2;
            data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
            return;
        case 4:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -512;
                data->stepTimer = 24;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 40);
            if (--data->stepTimer == 0) {
                self->phase = 3;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            break;
    }
}
