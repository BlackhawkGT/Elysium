#include "callbacks_entity.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F6B50 */
void Crate_RunGroundSteps(Model *self)
{
    switch (Crate_TakeDamage(self)) {
        case 1:
            ENTITY_START_STATE(self, 4);
            Crate_BreakApart(self);
            break;
        case 2:
            if ((self->travelHeadingData.travelHeading & 0x40) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        default:
            g_crateGroundSteps[(uint8_t)self->step](self);
            if ((self->spawn.settings.spawnSetting & 0x7f) == 1) {
                ENTITY_START_STATE(self, 3);
                self->spawn.settings.spawnSetting4 = 1;
                self->travelHeadingData.collisionMode = (self->travelHeadingData.collisionMode | 8) & ~0x30;
                self->onEntity = 0;
                ClearCollisionLinksForOwner(self);
                return;
            }
            if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
                if (TryPlayerLiftEntity(self, 0) != 0) {
                    ENTITY_START_STATE(self, 2);
                    self->spawn.settings.spawnSetting4 = 1;
                    self->travelHeadingData.collisionMode = (self->travelHeadingData.collisionMode | 8) & ~0x30;
                    self->onEntity = 0;
                    ClearCollisionLinksForOwner(self);
                    self->spawn.settings.spawnSetting2 = 1;
                    return;
                }
            }
            break;
    }
}
