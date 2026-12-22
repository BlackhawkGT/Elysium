#include "audio_state.h"
#include "callbacks_entity.h"
#include "crumbling_floor_states.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_tables.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800FEA68 */
int16_t g_breakableFloorPieceSpots[3][2] = { { -2624, 0 }, { 2112, 0 }, { 0, -2624 } };

/* 0x800F7520 */
void UpdateBreakableFloor(Model *self)
{
    BreakableFloorData *data = BREAKABLE_FLOOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->spawn.settings.spawnSetting4 = 0;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_breakableFloorStates[self->state](self);
    if ((self->variant == 1 || self->variant == 2) && (signed char)self->spawn.settings.spawnSetting4 != 0) {
        BreakableFloor_AddHitCapsules(self);
        data->hit = 0;
        data->hitXZData.coordinates.hitX = self->previousPosition.x.parts.units;
        data->hitXZData.coordinates.hitZ = self->previousPosition.z.parts.units;
    }
}

/* 0x800F7CF0 */
void BreakableFloor_AddHitCapsules(Model *self)
{
    ResidualVector end, start;
    int offset;
    HitRecord *hit = HIT_RECORD_DATA(self);
    if (self->variant != 2) {
        end.y = self->position.components.y.parts.units + 32;
        start.y = self->position.components.y.parts.units + 32;
    } else if ((self->rotation.heading & 0x400) == 0) {
        end.z = self->position.components.z.parts.units;
        start.z = self->position.components.z.parts.units;
    } else {
        end.x = self->position.components.x.parts.units;
        start.x = self->position.components.x.parts.units;
    }
    for (offset = -175; offset <= 175; offset += 175) {
        if (self->variant != 2) {
            end.x = self->position.components.x.parts.units + offset;
            start.x = self->position.components.x.parts.units + offset;
            end.z = self->position.components.z.parts.units + 175;
            start.z = self->position.components.z.parts.units - 175;
        } else {
            if ((self->rotation.heading & 0x400) == 0) {
                end.x = self->position.components.x.parts.units + offset;
                start.x = self->position.components.x.parts.units + offset;
            } else {
                end.z = self->position.components.z.parts.units + offset;
                start.z = self->position.components.z.parts.units + offset;
            }
            end.y = self->position.components.y.parts.units - 81;
            start.y = self->position.components.y.parts.units - 431;
        }
        AddHitCapsule(&end.x, 18, &start.x, 18, hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x402000),
                      HIT_NO_DANGER_WARNING | HIT_BODY);
    }
}

/* 0x800F7EB0 */
void BreakableFloor_SpawnThreePieces(Model *self)
{
    Model *piece;
    uint32_t pieceKind;
    uint16_t floorHeight;
    EntityPosition position;
    int xOffset;
    int zOffset;
    const unsigned char *spots;
    int flags;
    floorHeight = GetEntityFloorHeight((struct EntityBody *)self);
    PlaySoundAt(SOUND_BREAKABLE_FLOOR_COLLAPSE, &self->position.coordinates);
    pieceKind = 2;
    flags = 1;
    spots = (const unsigned char *)g_breakableFloorPieceSpots;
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
            piece->acceleration.y = floorHeight;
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

/* 0x800F8064 */
void BreakableFloor_SpawnBreakEffects(Model *self)
{
    EntityPosition spot;
    Model *spawned;
    int x;
    int i;
    int across;
    int down;
    PlaySoundAt(SOUND_BREAKABLE_FLOOR_HIT_SHATTER, &self->position.coordinates);
    spawned = CreateCommonModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->spawnFlags |= 2;
        spawned->type = 8;
        spawned->variant = 0;
        spawned->position.coordinates = self->position.coordinates;
        MovePositionAtHeading(&spawned->position.coordinates, self->rotation.heading, 0, -2048, -256);
        spawned->spawn.values.spawnValue = 256;
        spawned->spawn.values.spawnValue2 = 20;
    }
    spawned = CreateCommonModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->spawnFlags |= 2;
        spawned->type = 8;
        spawned->variant = 0;
        spawned->position.coordinates = self->position.coordinates;
        MovePositionAtHeading(&spawned->position.coordinates, self->rotation.heading, 0, -2048, 256);
        spawned->spawn.values.spawnValue = 256;
        spawned->spawn.values.spawnValue2 = 20;
    }
    for (x = -4, across = -224; x < 4; x++, across += 64) {
        for (i = 0, down = -1024; i < 4; i++, down -= 2048) {
            spawned = CreateStageModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = self->type;
                spawned->subtype = self->subtype;
                spawned->variant = self->variant;
                spawned->spawn.settings.spawnSetting = 2;
                spawned->spawn.settings.spawnSetting2 = 5;
                spawned->spawnFlags |= 2;
                spot = self->position.coordinates;
                MovePositionAtHeading(&spot, self->rotation.heading, across * 16, down, 0);
                spawned->position.coordinates = spot;
                COPY_FACING(spawned->rotation, self->rotation);
                spawned->rotation.pitch += (rand() & 0x7ff) - 1024;
                spawned->rotation.heading += (rand() & 0x7ff) - 1024;
                spawned->rotation.roll += (rand() & 0x7ff) - 1024;
                spawned->acceleration.y = self->position.components.y.parts.units;
                spawned->velocity.x = ((rand() & 7) - 4) << 4;
                spawned->velocity.y = -(((rand() & 0xf) - 4) * 16);
                spawned->velocity.z = ((rand() & 7) - 4) << 4;
            }
        }
    }
}

/* 0x800F7C10 */
void BreakableFloor_BounceAndVanish(Model *self)
{
    int value = (signed char)self->spawn.settings.spawnSetting;
    switch (value) {
        case 2:
        case 3:
            if (self->step == 0) {
                self->step++;
                self->targetZData.countdown = 12;
                self->airborne = 1;
                value = -self->velocity.y;
                value >>= 1;
                self->velocity.y = value;
            }
            self->flags ^= ENTITY_VISIBLE;
            self->velocity.y += 48;
            self->targetZData.countdown--;
            if (self->targetZData.countdown == 0) {
                ENTITY_START_STATE(self, 3);
            }
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
            return;
    }
    ENTITY_START_STATE(self, 3);
}

/* 0x800F8314 */
void BreakableFloor_ScatterSixteenPieces(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Model *piece;
    int count;
    ResidualVector scatter;
    PlaySoundAt(SOUND_BREAKABLE_FLOOR_SHATTER, &self->position.coordinates);
    for (count = 0; count < 16; count++) {
        piece = CreateStageModel();
        if (piece != 0) {
            piece->flags = 1;
            piece->type = self->type;
            piece->subtype = self->subtype;
            piece->variant = self->variant;
            piece->spawn.settings.spawnSetting = 3;
            piece->spawn.settings.spawnSetting2 = 5;
            piece->spawnFlags |= 2;
            piece->position.components = self->position.components;
            scatter = MakeHeadingVectorXZ(rand() & 0xfff, ((rand() & 0xff) + 16) << 4);
            MoveEntityLocal((struct EntityBody *)piece, scatter.x, scatter.y, scatter.z);
            COPY_FACING(piece->rotation, self->rotation);
            piece->rotation.pitch += (rand() & 0x7ff) - 1024;
            piece->rotation.heading += (rand() & 0x7ff) - 1024;
            piece->rotation.roll += (rand() & 0x7ff) - 1024;
            piece->acceleration.y = GetEntityFloorHeight((struct EntityBody *)self);
            piece->velocity.x = ((rand() & 7) - 4) * 16;
            piece->velocity.y = self->velocity.y;
            if (FixingOriginalBugs()) piece->velocity.y = 0; /* bug fix */
            piece->velocity.z = ((rand() & 7) - 4) * 16;
        }
    }
}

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
