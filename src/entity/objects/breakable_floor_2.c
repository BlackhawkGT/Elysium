#include "world_functions.h"
#include "weapon_functions.h"
#include "units.h"
#include "scalar_types.h"
#include "save_state_views.h"
#include "player_views.h"
#include "player.h"
#include "models_misc.h"
#include "game_macros.h"
#include "game_globals.h"
#include "game_functions.h"
#include "flag_names.h"
#include "fixed_point.h"
#include "event_scene.h"
#include "entity_views.h"
#include "entity.h"
#include "effects_small.h"
#include "drache_ships.h"
#include "object_functions.h"
#include "player_record.h"
#include "sound_names.h"
#include "entity_animation_functions.h"

/* 0x800F7760 */
void BreakableFloor_BreakAndRespawn(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int value;
    Player *player = &g_player;
    BreakableFloorData *hit = BREAKABLE_FLOOR_DATA(self);
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        switch (self->step) {
            case 0:
                self->step++;
                self->flags |= ENTITY_VISIBLE;
                self->targetZData.countdown = 100;
                self->spawn.settings.spawnSetting4 = 1;
                return;
            case 1:
                self->spawn.settings.spawnSetting4 = 1;
                value = hit->hit;
                if ((value & HIT_DAMAGE) && (value & (HIT_HEAVY | HIT_FROM_PLAYER))) {
                    self->spawn.settings.spawnSetting4 = 0;
                    hit->hit = 0;
                    BREAKABLE_FLOOR_DATA(self)->hitXZData.hitXZ = 0;
                    BREAKABLE_FLOOR_DATA(self)->signal = 0;
                    BREAKABLE_FLOOR_DATA(self)->unusedBreakWord = 0;
                    if (self->variant == 2) {
                        ENTITY_START_STATE(self, 2);
                        BreakableFloor_SpawnBreakEffects(self);
                        return;
                    }
                    goto next;
                }
                if (self->variant == 0) {
                    if ((signed char)player->onEntity != 0 &&
                        ((uintptr_t)player->groundEntity & 0x1fffff) == ((uintptr_t)self & 0x1fffff)) {
                        self->targetZData.countdown -= 2;
                        value = self->targetZData.countdown & 0xfffe;
                        if (value == 50) {
                            AttachEntityModelVariant(self, g_breakableFloorModels + 5);
                            PlaySoundAt(SOUND_BREAKABLE_FLOOR_CRACK, &self->position.coordinates);
                        } else if (value == 0) {
                        next:
                            self->flags ^= ENTITY_VISIBLE;
                            self->step++;
                            self->phase = 0;
                            self->targetZData.countdown = g_breakableFloorRespawnDelays[self->variant];
                            ClearCollisionLinksForOwner(self);
                            if (self->variant == 0) {
                                BreakableFloor_SpawnThreePieces(self);
                            } else {
                                BreakableFloor_ScatterSixteenPieces(self);
                            }
                            return;
                        }
                    } else {
                        value = self->targetZData.countdown++;
                        if ((uint32_t)value >= 100) {
                            self->targetZData.countdown = 100;
                        } else if (value == 50) {
                            AttachEntityModelVariant(self, g_breakableFloorModels);
                        }
                    }
                } else if (self->variant == 3) {
                    switch (self->phase) {
                        case 0:
                            if (ReadAreaSignal(hit->signal, 2) != 0) {
                                self->phase++;
                                self->targetZData.countdown = 16;
                                SetSecondaryMotionModeBits(self, 1, 0);
                                PlaySoundAt(SOUND_FLOOR_VANISH, &self->position.coordinates);
                                return;
                            }
                            break;
                        case 1:
                            value = --self->targetZData.countdown;
                            if (value == 0) {
                                self->step++;
                                self->phase = 0;
                                self->flags ^= ENTITY_VISIBLE;
                                ClearCollisionLinksForOwner(self);
                                return;
                            }
                            self->tint = value | value << 5 | value << 10;
                            break;
                    }
                }
                QueueCollisionProbe(self, 1, 0, 0);
                return;
            case 2:
                if (self->variant == 3) {
                    if (ReadAreaSignal(hit->signal, 2) == 0) {
                        return;
                    }
                } else {
                    if (--self->targetZData.countdown != 0) {
                        return;
                    }
                    if (g_currentStage == 0x58) {
                        AttachEntityModelDefault(self);
                        PlaySoundAt(SOUND_FLOOR_APPEAR, &self->position.coordinates);
                    } else {
                        AttachEntityModelVariant(self, g_breakableFloorModels + self->variant);
                        PlaySoundAt(SOUND_BREAKABLE_FLOOR_REFORM, &self->position.coordinates);
                    }
                }
                self->flags |= ENTITY_VISIBLE;
                self->step++;
                self->targetZData.countdown = 2;
                self->tint = 0;
                SetSecondaryMotionModeBits(self, 1, 0);
            case 3:
                self->targetZData.countdown++;
                value = self->targetZData.countdown;
                if (value == 16) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    if (self->variant == 0 || self->variant == 3) {
                        SetSecondaryMotionModeBits(self, 0, 0);
                    }
                }
                self->tint = value | value << 5 | value << 10;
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
