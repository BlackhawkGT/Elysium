#include "entity.h"
#include "entity_animation_functions.h"
#include "game_functions.h"
#include "map_piece.h"
#include "sound_names.h"
#include "struct_copies.h"

extern void (*g_calincaRuinsAppearingFloorStates[])(Model *self);

/* 0x800FA768 */
void UpdateCalincaRuinsAppearingFloor(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_calincaRuinsAppearingFloorStates[self->state](self);
}

/* 0x800FA7EC */
void CalincaRuinsAppearingFloor_Init(Model *self)
{
    self->flags &= ~ENTITY_VISIBLE;
    ENTITY_START_STATE(self, 1);
    ZeroWordRange(&self->data, &self->data.words[3]);
    if (AttachEntityModelDefault(self)) {
        self->scale.x = 5120;
        self->scale.y = 512;
        self->scale.z = 5120;
        self->airborne = 0;
        self->onEntity = 0;
        self->groundEntity = 0;
        self->entityCollision = 0;
    }
}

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
