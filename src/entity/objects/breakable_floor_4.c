#include "entity.h"
#include "flag_names.h"
#include "sound_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player.h"
#include "breakable_floor_setup.h"
#include "character_functions.h"
#include "effects_small.h"
#include "fixed_point.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_animation_functions.h"

/* 0x800F7600 */
void BreakableFloor_Init(Model *self)
{
    BreakableFloorData *data = BREAKABLE_FLOOR_DATA(self);
    int attached;
    ENTITY_START_STATE(self, 1);
    ZeroWordRange(data, &self->data.words[3]);
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        if (g_currentStage == 0x58) {
            attached = AttachEntityModelDefault(self);
        } else {
            attached = AttachEntityModelVariant(self, g_breakableFloorModels + self->variant);
        }
        if (!attached) {
            return;
        }
        self->collisionShape = &g_breakableFloorCollisionShape;
    } else {
        if (!AttachEntityModelVariant(self,
                                      &g_breakableFloorModels[4] + (signed char)self->spawn.settings.spawnSetting2)) {
            return;
        }
        if ((signed char)self->spawn.settings.spawnSetting == 1) {
            self->collisionShape = &g_breakableFloorKind1CollisionShape;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
        } else {
            self->collisionShape = &g_breakableFloorKind2CollisionShape;
        }
    }
    if (self->variant != 0 && self->variant != 3) {
        SetSecondaryMotionModeBits(self, 1, 0);
    }
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    if (self->variant == 3) {
        data->signal = FindAreaSignalForEntity(self, 3);
        self->step = 2;
        self->phase = 0;
        self->flags &= ~ENTITY_VISIBLE;
    }
}

/* 0x800FEA38 */
CollisionShape g_breakableFloorCollisionShape = { -256, 256, -64, 0, -256, 256 };

/* 0x800FEA44 */
CollisionShape g_breakableFloorKind1CollisionShape = { -100, 100, -64, 0, -100, 100 };

/* 0x800FEA50 */
CollisionShape g_breakableFloorKind2CollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x800FEA5C */
uint8_t g_breakableFloorModels[12] = { 0, 7, 6, 0, 0, 1, 2, 3, 4, 5, 6, 0 };

/* 0x800FA85C */
void CalincaRuinsAppearingFloor_AppearOnFlag(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &g_player;
    uint32_t level;
    switch (self->step) {
        case 0:
            if (IsGameFlagSet(g_calincaRuinsAppearingFloorTriggers[self->variant]) &&
                player->position.components.y.parts.units <= -512) {
                self->step++;
                self->flags |= ENTITY_VISIBLE;
                self->targetZData.countdown = 3;
                self->tint = 0xc63;
                SetSecondaryMotionModeBits(self, 1, 0);
                PlaySoundAt(SOUND_FLOOR_APPEAR, &self->position.coordinates);
                SetMapPieceState(
                    g_mapCells[g_mapCellCountX * ((signed char)self->spawn.settings.spawnSetting2 - g_mapCellMinZ) +
                               ((signed char)self->spawn.settings.spawnSetting - g_mapCellMinX)]
                        .attribute,
                    1);
            }
            break;
        case 1:
            self->targetZData.countdown++;
            level = self->targetZData.countdown;
            if (level == 16) {
                ENTITY_RESET_PHASE(self);
                self->step++;
            }
            self->tint = level | level << 5 | level << 10;
            break;
    }
}
