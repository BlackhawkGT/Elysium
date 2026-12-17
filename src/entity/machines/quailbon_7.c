#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "quailbon.h"
#include "scalar_types.h"
#include "entity_views.h"
#include "machine_functions.h"
#include "sound_names.h"

/* 0x800ECE28 */
void Quailbon_TurnAndPrepareToFire(Actor *self)
{
    int result;
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 1;
            *(uint16_t *)&data->actionData.bytes.action = 0;
            self->headPitchData.targetCell = ((uint16_t)g_quailbonTargetCellX << 8) + (uint16_t)g_quailbonTargetCellZ;
            self->pitchSpeed = 0;
        case 1:
            result = TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (result == 0) {
                self->animation = 21;
                self->phase++;
            }
            if (--self->pitchSpeed == -1) {
                self->pitchSpeed = 23;
                PlaySoundAt(SOUND_QUAILBON_TURN, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 22;
                self->phase++;
                data->stepTimer = 40;
                PlaySoundAt(0x1c3, &self->position.coordinates);
                return;
            }
            break;
        case 3:
            if (--data->stepTimer == 0) {
                self->animation = 23;
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                if (self->headPitchData.targetCell != g_quailbonTargetCellX * 256 + g_quailbonTargetCellZ) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                data->actionData.actionAndPhase = 0;
                self->step = 12;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EE3D0 */
void Quailbon_RealignToGrid(Actor *self)
{
    int turnLeft;
    uint32_t aligned;
    uint32_t heading;
    int cellX;
    int cellZ;
    /* Only the whole-unit halves are set; the fraction halves keep whatever is on the stack. */
    EntityPosition cellCenter = {0}; /* original stack */
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            aligned = Quailbon_IsAlignedToGrid(self);
            if (aligned != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            data->status &= QUAILBON_BUSY;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            if ((data->status & QUAILBON_BUSY) == 0) {
                data->actionData.actionAndPhase = 2;
            }
            cellZ = self->position.components.z.parts.units;
            cellX = self->position.components.x.parts.units;
            cellZ += 512;
            cellCenter.x.parts.units = (cellX & -0x400) + 512;
            cellCenter.y.parts.units = self->position.components.y.parts.units;
            cellCenter.z.parts.units = cellZ & -0x400;
            heading = GetHeadingTo(&cellCenter, &self->position.coordinates);
            data->goalHeading = heading;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (turnLeft != 0) {
                self->velocity.z = 0;
                return;
            }
            self->phase++;
            break;
        case 2:
            break;
        default:
            return;
    }
    aligned = Quailbon_IsAlignedToGrid(self);
    if (aligned != 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return;
    }
    Quailbon_AccelerateAndMove(self, 0, 0, -512);
}
