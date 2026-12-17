#include "audio_state.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "player_struct.h"
#include "quailbon.h"
#include "random.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EC978 */
void Quailbon_WaitAndPickNextCell(Actor *self)
{
    int value;
    int heading;
    QuailbonData *data = QUAILBON_DATA(self);
    if (self->phase == 0) {
        value = Quailbon_TargetPlayer(self);
        if (value != 0) {
            return;
        }
        data->status &= QUAILBON_BUSY;
        ENTITY_START_PHASE(self, 1);
        self->tint = ENTITY_TINT_NORMAL;
        self->velocity.z = 0;
        self->acceleration.x = 0;
        self->acceleration.z = 0;
        self->headTurnData.aimPitch = 0;
        data->stepTimer = 5;
        data->goalHeading = -1;
        Quailbon_AccelerateAndMove(self, 0, 0, 0);
        data->cellIndex = data->cellRow * 7 + data->cellColumn;
        if ((data->status & QUAILBON_BUSY) == 0) {
            data->actionData.actionAndPhase = 1;
        }
    }
    value = data->goalHeading;
    if (value >= 0) {
        TurnEntityToward((struct EntityBody *)self, value, 64);
    }
    data->stepTimer--;
    if (data->stepTimer == 0 && (value = Quailbon_TargetPlayer(self), value == 0)) {
        value = Quailbon_HeadTowardCell(self, data->cellColumn, data->cellRow);
        if (value < 0) {
            data->stepTimer = 16;
            heading = GetHeadingTo(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates);
            data->goalHeading = ((short)heading + 512) & 0xc00;
        } else {
            if (value > 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            } else {
                data->stepTimer = 16;
            }
        }
        Quailbon_DecideAttackRange(self, data);
    }
}
