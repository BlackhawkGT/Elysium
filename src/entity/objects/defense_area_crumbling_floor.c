#include "callbacks_entity.h"
#include "character_functions.h"
#include "crumbling_floor_states.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "sound_names.h"
#include "state_tables.h"

/* 0x800F22AC */
void DefenseAreaCrumblingFloor_SpawnThreePieces(Model *self)
{
    Model *piece;
    uint32_t pieceKind;
    EntityPosition position;
    int xOffset;
    int zOffset;
    const unsigned char *spots;
    int flags;
    pieceKind = 2;
    flags = 1;
    spots = (const unsigned char *)g_defenseAreaCrumblingFloorPieceSpots;
    zOffset = pieceKind;
    xOffset = 0;
    for (; pieceKind < 5; pieceKind++) {
        piece = CreateStageModel();
        if (piece != 0) {
            piece->flags = flags;
            piece->type = self->type;
            piece->subtype = self->subtype;
            piece->variant = self->variant;
            piece->spawn.settings.spawnSetting = flags;
            piece->spawn.settings.spawnSetting2 = pieceKind;
            piece->spawnFlags |= 2;
            position = self->position.coordinates;
            MovePositionAtHeading(&position, self->rotation.heading, *(short *)(xOffset + (uintptr_t)spots), 0,
                                  *(short *)(zOffset + (uintptr_t)spots));
            position.y.parts.units += 30;
            piece->position.coordinates = position;
            COPY_FACING(piece->rotation, self->rotation);
            piece->rotation.pitch += (rand() & 0xff) - 128;
            piece->rotation.heading += (rand() & 0xff) - 128;
            piece->rotation.roll += (rand() & 0xff) - 128;
        }
        zOffset += 4;
        xOffset += 4;
    }
}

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
                            DefenseAreaCrumblingFloor_SpawnThreePieces(self);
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

/* 0x800F1EFC */
void DefenseAreaCrumblingFloor_Init(Model *self)
{
    ENTITY_START_STATE(self, 1);
    ZeroWordRange(&self->data, &self->data.words[3]);
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        if (!AttachEntityModelVariant(self, g_defenseAreaCrumblingFloorModels + (unsigned)self->variant))
            return;
        self->collisionShape = &g_defenseAreaCrumblingFloorCollisionShape;
    } else {
        if (!AttachEntityModelVariant(self, g_defenseAreaCrumblingFloorKindModels +
                                                (signed char)self->spawn.settings.spawnSetting2))
            return;
        if ((signed char)self->spawn.settings.spawnSetting == 1) {
            self->collisionShape = &g_defenseAreaCrumblingFloorKind1CollisionShape;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.y = (uint16_t)GetEntityFloorHeight(self);
        }
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->flags |= ENTITY_VISIBLE;
    self->groundEntity = 0;
    self->entityCollision = 0;
}

/* 0x800F1E74 */
void UpdateDefenseAreaCrumblingFloor(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->spawn.settings.spawnSetting4 = 0;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_defenseAreaCrumblingFloorStates[self->state](self);
}
