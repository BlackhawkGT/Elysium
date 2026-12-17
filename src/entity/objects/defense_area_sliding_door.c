#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "object_effect_records.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "audio_state.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "event_scene.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "state_tables.h"
#include "defense_area_sliding_door.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F45CC */
void UpdateDefenseAreaSlidingDoor(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_defenseAreaSlidingDoorStates[self->state](self);
}

/* 0x800F4640 */
void DefenseAreaSlidingDoor_Init(Model *self)
{
    Model *otherHalf;
    int cell;
    if (!AttachEntityModelVariant(self, &self->variant)) {
        return;
    }
    self->collisionShape = g_slidingDoorCollisionShape;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->flags &= ~ENTITY_VISIBLE;
    ENTITY_START_STATE(self, 1);
    if (!self->variant) {
        otherHalf = CreateStageModel();
        if (otherHalf) {
            otherHalf->flags = 1;
            otherHalf->type = 0x58;
            otherHalf->variant = 1;
            otherHalf->position.coordinates = self->position.coordinates;
            COPY_FACING(otherHalf->rotation, self->rotation);
            otherHalf->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting3;
            otherHalf->spawn.settings.spawnSetting4 = self->spawn.settings.spawnSetting4;
        }
        cell = g_mapCellCountX * ((signed char)self->spawn.settings.spawnSetting2 - g_mapCellMinZ) +
               ((signed char)self->spawn.settings.spawnSetting - g_mapCellMinX);
        SetMapPieceState(g_mapCells[cell].attribute, 0);
    }
}

/* 0x800F4904 */
void DefenseAreaSlidingDoor_SlideOpen(Model *self)
{
    int speed;
    uint8_t *timer = self->data.bytes;
    switch (self->step) {
        case 0:
            *(uint16_t *)timer = 8;
            self->step = 1;
            self->flags |= ENTITY_VISIBLE;
            if (self->variant == 0) {
                PlaySoundAt(SOUND_DOOR_OPEN, &self->position.coordinates);
            }
        case 1:
            *(short *)timer = *(short *)timer - 1;
            if (*(short *)timer == 0) {
                self->step++;
                self->flags &= ~ENTITY_VISIBLE;
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_DOOR_STOP, &self->position.coordinates);
                }
            }
            speed = -448;
            if (self->variant != 0) {
                speed = 448;
            }
            MoveEntityLocal((struct EntityBody *)self, speed, 0, 0);
            break;
        case 2:
            break;
    }
}

/* 0x800F4774 */
void DefenseAreaSlidingDoor_WaitForPlayer(Model *self)
{
    int frontDistance;
    int sideDistance;
    int isSet;
    frontDistance = self->position.components.x.parts.units - g_player.position.components.x.parts.units;
    sideDistance = self->position.components.z.parts.units - g_player.position.components.z.parts.units;
    if ((self->rotation.heading & 0x400) == 0) {
        frontDistance = sideDistance;
        sideDistance = self->position.components.x.parts.units - g_player.position.components.x.parts.units;
    }
    if (frontDistance + 1024U < 2048 && sideDistance + 256U < 512) {
        frontDistance = (signed char)self->spawn.settings.spawnSetting3;
        if (frontDistance != 0) {
            isSet = IsGameFlagSet(g_slidingDoorLockFlags[(signed char)self->spawn.settings.spawnSetting4]);
            if (isSet != 0) {
                SetGameFlag(frontDistance + 0x710);
                return;
            }
            ClearGameFlag(frontDistance + 0x710);
        }
        ENTITY_START_STATE(self, 2);
        self->flags |= ENTITY_VISIBLE;
        if (self->variant == 0) {
            SetMapPieceState(
                g_mapCells[g_mapCellCountX * ((signed char)self->spawn.settings.spawnSetting2 - g_mapCellMinZ) +
                           ((signed char)self->spawn.settings.spawnSetting - g_mapCellMinX)]
                    .attribute,
                1);
        }
    } else if (self->variant == 0) {
        frontDistance = (signed char)self->spawn.settings.spawnSetting3;
        if (frontDistance != 0) {
            isSet = IsGameFlagSet(g_slidingDoorLockFlags[(signed char)self->spawn.settings.spawnSetting4]);
            if (isSet != 0) {
                ClearGameFlag(frontDistance + 0x710);
            }
        }
    }
}
