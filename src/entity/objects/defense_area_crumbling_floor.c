#include "callbacks_entity.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "object_functions.h"
#include "object_model_numbers.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sound_names.h"

/* 0x800F1FD8 */
void DefenseAreaCrumblingFloor_CrumbleUnderPlayer(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &g_player;
    int countdown;
    int isGameFlagSet;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        switch (self->step) {
            case 0:
                self->step++;
                self->flags |= ENTITY_VISIBLE;
                self->targetZData.countdown = 80;
                self->spawn.settings.spawnSetting4 = 1;
                return;
            case 1:
                self->spawn.settings.spawnSetting4 = 1;
                if (self->variant == 0) {
                    isGameFlagSet = IsGameFlagSet(FLAG_HIGH_GRAVITY);
                    if (isGameFlagSet != 0 && (signed char)player->onEntity != 0 &&
                        ((uintptr_t)player->groundEntity & 0x1fffff) == ((uintptr_t)self & 0x1fffff)) {
                        self->targetZData.countdown -= 2;
                        countdown = self->targetZData.countdown & 0xfffe;
                        if (countdown == 40) {
                            AttachEntityModelVariant(self, g_crumblingFloorCrackedModel);
                            PlaySoundAt(SOUND_CRUMBLING_FLOOR_CRACK, &self->position.coordinates);
                        } else if (countdown == 0) {
                            self->flags ^= ENTITY_VISIBLE;
                            self->step++;
                            self->phase = countdown;
                            self->targetZData.countdown = g_crumblingFloorRespawnDelays[self->variant];
                            ClearCollisionLinksForOwner(self);
                            BreakableFloor_DefenseArea_SpawnThreePieces(self);
                            PlaySoundAt(SOUND_CRUMBLING_FLOOR_BREAK, &self->position.coordinates);
                            return;
                        }
                    }
                }
                QueueCollisionProbe(self, 1, 0, 0);
                return;
        }
    } else {
        if ((signed char)self->spawn.settings.spawnSetting == 3) {
            self->state++;
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
            return;
        }
        self->velocity.y += 48;
        if (self->acceleration.y <= self->position.components.y.parts.units + 32) {
            self->state++;
        }
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    }
}
