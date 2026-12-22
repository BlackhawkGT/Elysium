#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_shadows.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "models_misc.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "sliding_stone_pillar_states.h"
#include "sliding_stone_pillar_tables.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800FBBC4 */
/* The two spawn bits select half-turn and quarter-turn offsets. */
void SlidingStonePillar_Init(Model *self)
{
    SlidingStonePillarData *data = SLIDING_STONE_PILLAR_DATA(self);
    uint8_t oldFlags;
    int attached;
    uint32_t halfTurn;
    uint32_t quarterTurn;
    ENTITY_START_STATE(self, 1);
    attached = AttachEntityModelDefault(self);
    if (attached != 0) {
        oldFlags = self->flags;
        self->maxLife = 1;
        self->life = 1;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        self->onEntity = 0;
        self->collisionShape = g_slidingStonePillarCollisionShape;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->flags = oldFlags | ENTITY_DRAWN_OFF_SCREEN;
        ZeroWordRange(&self->data, &self->data.words[3]);
        halfTurn = self->spawn.settings.spawnSetting & 1;
        quarterTurn = self->spawn.settings.spawnSetting & 2;
        data->tilt = (halfTurn << 11) + (quarterTurn << 9);
    }
}

/* 0x800FBC74 */
void SlidingStonePillar_SlideBackAndForth(Model *self)
{
    SlidingStonePillarData *data;
    EntityPosition *position;
    SmallEntity *dust;
    EntityStats *stats;
    uint8_t angle;
    short bottom[4];
    short top[4];
    LongVector rotated;
    data = SLIDING_STONE_PILLAR_DATA(self);
    if (data->started == 0) {
        if (IsGameFlagSet(g_slidingStonePillarTriggers[self->variant]) != 0) {
            data->started = 1;
        }
        return;
    }
    switch (self->step) {
        case 0:
            data->timer = 30;
            self->moveHeading = self->pitchSpeed = self->velocity.z = 0;
            self->step = 1;
        case 1:
            if (--data->timer == 0) {
                self->step = 2;
            }
            break;
        case 2:
            data->lift = 4096;
            PlaySoundAt(SOUND_GRINDING, &self->position.coordinates);
            self->step = 3;
        case 3:
            self->velocity.z -= 128;
            if (self->velocity.z < -512) {
                self->velocity.z = -512;
            }
            data->lift += self->velocity.z;
            if (data->lift > 0) {
                break;
            }
            self->velocity.z = 0;
            StartCameraShakeAt(2048, 768, 512, 2048, &self->position.coordinates);
            data->timer = 16;
            self->moveHeading = 8;
            self->step = 4;
            PlaySoundAt(SOUND_SLIDING_STONE_PILLAR_STOP, &self->position.coordinates);
        case 4:
            RotateVectorY(&rotated, data->tilt + 3072, 0, 0, self->moveHeading * data->timer);
            self->rotation.pitch = rotated.x >> 16;
            self->rotation.roll = rotated.z >> 16;
            self->moveHeading = -self->moveHeading;
            if (--data->timer == 0) {
                self->step = 0;
                data->tilt = (data->tilt + ANGLE_180) & ANGLE_MASK;
                self->rotation.roll = self->rotation.pitch = 0;
            }
            break;
    }
    position = &self->position.coordinates;
    MovePositionAtHeading(position, data->tilt, 0, 0, self->velocity.z);
    stats = g_entityVariantStats[self->type];
    bottom[0] = self->position.components.x.parts.units;
    bottom[1] = self->position.components.y.parts.units + 128;
    bottom[2] = self->position.components.z.parts.units;
    top[0] = bottom[0];
    top[1] = bottom[1] + 640;
    top[2] = bottom[2];
    AddHitCapsule(bottom, 32, top, 32, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    if (NEXT_RANDOM2() & 7) {
        return;
    }
    if (NEXT_RANDOM2() & 1) {
        dust = CreateSmallEntity();
        if (dust == 0) {
            return;
        }
        dust->flags = 3;
        dust->type = 0xf;
        dust->variant = 1;
        dust->spawnFlags |= SPAWN_LATE_UPDATE;
        angle = (NEXT_RANDOM2() & 7) << 3;
        dust->position.x = (g_sinTable64[angle] * 80 >> 12) + self->position.components.x.parts.units;
        dust->position.z = (g_cosTable64[angle] * 80 >> 12) + self->position.components.z.parts.units;
        dust->position.y = self->position.components.y.parts.units + 144;
        dust->extra.ownerIndex = self->index;
        *(uint16_t *)&dust->spawn.values.spawnValue = 512;
        dust->spawn.settings.spawnSetting3 = (NEXT_RANDOM2() & 0xf) + 16;
        dust->spawn.settings.spawnSetting4 = 32;
        dust->step = NEXT_RANDOM2() & 0x3f;
        dust->phase = 8;
        dust->subPhase = 16 - (NEXT_RANDOM2() & 7);
        PlaySoundAt(SOUND_SLIDING_STONE_PILLAR_DUST, position);
    } else {
        dust = CreateSmallEntity();
        if (dust == 0) {
            return;
        }
        dust->flags = 3;
        dust->type = 0xf;
        dust->variant = 1;
        dust->spawnFlags |= SPAWN_LATE_UPDATE;
        angle = (NEXT_RANDOM2() & 7) << 3;
        dust->position.x = (g_sinTable64[angle] * 80 >> 12) + self->position.components.x.parts.units;
        dust->position.z = (g_cosTable64[angle] * 80 >> 12) + self->position.components.z.parts.units;
        dust->position.y = self->position.components.y.parts.units + 144;
        dust->extra.ownerIndex = self->index;
        *(uint16_t *)&dust->spawn.values.spawnValue = 512;
        dust->spawn.settings.spawnSetting3 = (NEXT_RANDOM2() & 0xf) + 32;
        dust->spawn.settings.spawnSetting4 = 32;
        dust->step = NEXT_RANDOM2() & 0x3f;
        dust->phase = (NEXT_RANDOM2() & 7) + 7;
        dust->subPhase = 23 - (NEXT_RANDOM2() & 7);
        PlaySoundAt(SOUND_SLIDING_STONE_PILLAR_DUST, position);
    }
}

/* 0x800FBAE0 */
void UpdateSlidingStonePillar(Model *self)
{
    ShortVector shadowSpot;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_slidingStonePillarStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        shadowSpot.x = self->position.components.x.parts.units;
        shadowSpot.y = self->position.components.y.parts.units + 768;
        shadowSpot.z = self->position.components.z.parts.units;
        AddShadowAt((struct EntityBody *)self, &shadowSpot.x, 96, 256, 0);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}
