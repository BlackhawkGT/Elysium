#include "frame_counter.h"
#include "ps1_libc.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "angles.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "quailbon.h"
#include "quailbon_path.h"
#include "entity_views.h"
#include "actor_animation_status.h"
#include "sound_names.h"
#include "quailbon_target_cells.h"

/* 0x800ECAF0 */
void Quailbon_MoveAcrossGrid(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    int value;
    switch (self->phase) {
        case 0:
            value = data->status & QUAILBON_BUSY;
            data->status = value;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            if ((data->status & QUAILBON_BUSY) == 0) {
                data->actionData.actionAndPhase = 2;
            }
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                break;
            }
            self->velocity.z = 0;
            self->phase++;
        case 2:
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            value = data->cellColumn + data->cellRow * 7;
            if (data->cellIndex != value) {
                if (g_quailbonGrid[value] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 1);
                    data->goalHeading ^= ANGLE_180;
                    data->cellIndex = value;
                    return;
                }
                value = Quailbon_AimTowardCell(self, data->cellColumn, data->cellRow);
                if (value > 0) {
                    if ((data->goalHeading ^ self->rotation.heading) & 0x400) {
                        self->phase = 3;
                        data->cellIndex = data->cellColumn + data->cellRow * 7;
                    }
                    return;
                }
                data->goalHeading = value;
                data->cellIndex = data->cellColumn + data->cellRow * 7;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            if (Quailbon_TargetPlayer(self) != 0) {
                return;
            }
            value = Quailbon_HeadTowardCell(self, data->cellColumn, data->cellRow);
            if (value == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (value < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (g_quailbonPathDepth < 4) {
                if (data->status & QUAILBON_BUSY) {
                    self->step = 0;
                } else {
                    self->step = 3;
                    data->actionData.actionAndPhase = 0;
                }
                ENTITY_RESET_PHASE(self);
                break;
            }
            self->phase = 1;
            data->cellIndex = data->cellColumn + data->cellRow * 7;
            break;
        case 3:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -512;
                data->stepTimer = 24;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 40);
            if (--data->stepTimer == 0) {
                self->phase = 2;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            return;
    }
    Quailbon_DecideAttackRange(self, data);
}

/* 0x800ED0C4 */
void Quailbon_FastMoveAcrossGrid(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    int value;
    int cell;
    switch (self->phase) {
        case 0:
            data->target = (uint8_t *)&g_player;
            value = data->status & QUAILBON_BUSY;
            data->status = value;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            data->cellIndex = data->cellColumn + data->cellRow * 7;
            if ((data->status & QUAILBON_BUSY) == 0) {
                data->actionData.actionAndPhase = 3;
            }
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                self->velocity.z = 0;
                break;
            }
            self->phase++;
        case 2:
            Quailbon_AccelerateAndMove(self, 0, 0, -768);
            cell = data->cellColumn + data->cellRow * 7;
            if (data->cellIndex != cell) {
                if (g_quailbonGrid[cell] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 1);
                    data->cellIndex = cell;
                    data->goalHeading ^= ANGLE_180;
                    break;
                }
                value = data->goalHeading;
                if (Quailbon_AimTowardCell(self, data->cellColumn, data->cellRow) > 0) {
                    if ((data->goalHeading ^ self->rotation.heading) & 0x400) {
                        self->phase = 3;
                        data->cellIndex = data->cellColumn + data->cellRow * 7;
                    }
                    return;
                }
                data->goalHeading = value;
                data->cellIndex = data->cellColumn + data->cellRow * 7;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            if (Quailbon_TargetPlayer(self) != 0) {
                return;
            }
            value = Quailbon_HeadTowardCell(self, data->cellColumn, data->cellRow);
            if (value == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (value < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (g_quailbonPathDepth >= 4) {
                if (data->status & QUAILBON_BUSY) {
                    self->step = 0;
                } else {
                    self->step = 5;
                    data->actionData.actionAndPhase = 0;
                }
                ENTITY_RESET_PHASE(self);
                break;
            }
            self->phase = 1;
            data->cellIndex = data->cellColumn + data->cellRow * 7;
            break;
        case 3:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -768;
                data->stepTimer = 15;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -768);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (--data->stepTimer == 0) {
                self->phase = 2;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            return;
    }
    Quailbon_DecideAttackRange(self, data);
}

/* 0x800ED5B0 */
void Quailbon_PickUpAndTossTarget(Actor *self)
{
    EntityBody *target;
    QuailbonData *data;
    /* The heading to the target in phase 1, the number of tries in phase 4. */
    int value;
    data = QUAILBON_DATA(self);
    target = (EntityBody *)data->target;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 0;
            self->velocity.z = 0;
        case 1:
            if (Quailbon_RealignIfTargetLost(self, target) == 0) {
                value = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
                if (TurnEntityToward((EntityBody *)self, value, 64) == 0) {
                    self->phase++;
                }
            }
            break;
        case 2:
            if (Quailbon_RealignIfTargetLost(self, target) == 0) {
                Quailbon_AccelerateAndMove(self, 0, 0, -512);
                if ((uint32_t)GetEntityDistance((EntityBody *)self, target) < 448) {
                    self->animation = 28;
                    self->phase++;
                    data->stepTimer = 5;
                }
            }
            break;
        case 3:
            if (--data->stepTimer == 0 && Quailbon_RealignIfTargetLost(self, target) == 0) {
                target->spawn.settings.spawnSetting = 1;
                self->phase++;
                data->status |= QUAILBON_CARRYING;
                PlaySoundAt(SOUND_QUAILBON_PICK_UP, &self->position.coordinates);
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                int cellX;
                int cellZ;
                EntityPosition landing;
                self->phase++;
                value = 0;
                do {
                    cellX = self->position.components.x.parts.units + 3072;
                    cellZ = self->position.components.z.parts.units + 3584;
                    cellX += (rand() & 0x7ff) + 1024;
                    cellZ -= (rand() & 0x7ff) + 1024;
                    cellX >>= 10;
                    cellZ >>= 10;
                    if (cellX > 6) {
                        cellX = 6;
                    }
                    if (cellZ < 0) {
                        cellZ = 0;
                    }
                    if (!(g_quailbonGrid[cellX + cellZ * 7] & 3)) {
                        break;
                    }
                } while (++value < 5);
                cellX <<= 10;
                cellZ <<= 10;
                cellX -= 2560;
                cellZ -= 3072;
                landing.x.parts.units = cellX;
                landing.z.parts.units = cellZ;
                landing.y.value = self->position.components.y.value;
                data->goalHeading = GetHeadingTo(&landing, &self->position.coordinates);
                target->velocity.z = -1632;
                target->velocity.x = 0;
                target->velocity.y = CalcArcSpeedY(&target->position.coordinates, &landing, 1632, 64, -1);
            }
            break;
        case 5:
            if (TurnEntityToward((EntityBody *)self, data->goalHeading, 64) == 0) {
                self->animation = 29;
                self->phase++;
                data->stepTimer = 8;
            }
            break;
        case 6:
            if (--data->stepTimer == 0) {
                target->spawn.settings.spawnSetting = 2;
                data->status &= ~QUAILBON_CARRYING;
                PlaySoundAt(SOUND_QUAILBON_PUT_DOWN, &self->position.coordinates);
            }
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}
