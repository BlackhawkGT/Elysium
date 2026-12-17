#include "ps1_libc.h"
#include "drache_ships.h"
#include "crumbling_floor_states.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "object_functions.h"
#include "player_views.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "game_records.h"
#include "shop_menu.h"
#include "hit_record.h"
#include "main_tables.h"
#include "player_hit_views.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"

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

/* 0x800FEA68 */
int16_t g_breakableFloorPieceSpots[3][2] = { { -2624, 0 }, { 2112, 0 }, { 0, -2624 } };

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

/* 0x800F22AC */
void BreakableFloor_DefenseArea_SpawnThreePieces(Model *self)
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
    spots = (const unsigned char *)g_breakableFloorDefenseAreaPieceSpots;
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
