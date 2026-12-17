#include "frame_counter.h"
#include "ps1_libc.h"
#include "angles.h"
#include "audio_state.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "poh.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800F123C */
void Poh_PickHeadingTowardPlayer(Actor *self, uint32_t playerDistance)
{
    PohData *data = POH_DATA(self);
    int random;
    if ((data->status & POH_PASSING_PLAYER) != 0) {
        if (playerDistance >= 640) {
            data->status &= ~POH_PASSING_PLAYER;
        }
        return;
    }
    if (data->timer != 0) {
        data->timer--;
        return;
    }
    random = rand();
    if ((random & 0x3f) != 0) {
        data->goalHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        return;
    }
    *(uint16_t *)&data->goalHeading += ((random >> 6) & 1) ? 400 : 0xfe70;
    data->timer = ((random >> 7) & 7) + 16;
}

/* 0x800F1180 */
void Poh_SpawnSmokePuffRandomly(Actor *self)
{
    Unit *dust;
    int random;
    unsigned int position;
    if ((g_frameCounter & 4) != 0) {
        dust = CreateCommonUnit();
        if (dust != 0) {
            dust->flags = 1;
            dust->type = 0;
            dust->spawnFlags |= 5;
            dust->variant = 3;
            random = rand();
            position = (uint16_t)self->position.components.x.parts.units + 128;
            position -= (uint16_t)random & 0xff;
            dust->position.x = position;
            random = rand();
            dust->position.y = self->position.components.y.parts.units - ((uint16_t)random & 0x3f);
            random = rand();
            position = (uint16_t)self->position.components.z.parts.units + 128;
            position -= (uint16_t)random & 0xff;
            dust->position.z = position;
            random = rand();
            dust->spawn.values.spawnValue = ((uint16_t)random & 0xf) + 0xa4;
        }
    }
}

/* 0x800F10EC */
void MovePohInZigzag(Actor *self)
{
    int zigzagPhase;
    short swing;
    PohData *data = POH_DATA(self);
    zigzagPhase = self->spawn.settings.spawnSetting + 1;
    swing = (short)(zigzagPhase & 0x1f) * 16;
    zigzagPhase &= 0x7f;
    self->spawn.settings.spawnSetting = zigzagPhase;
    self->rotation.heading = swing;
    if ((zigzagPhase & 0x20) != 0) {
        self->rotation.heading = ANGLE_45 - swing;
    }
    if ((self->spawn.settings.spawnSetting & 0x40) != 0) {
        self->rotation.heading = -self->rotation.heading;
    }
    self->rotation.heading = (data->goalHeading + self->rotation.heading) & ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
}

/* 0x800EF70C */
void Poh_Init(Actor *self)
{
    int signal;
    int index;
    int variant;
    int life;
    uint32_t result;
    uint32_t randomFrame;
    PohData *data = (PohData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->scale.y = 0;
    self->animation = 1;
    self->previousAnimation = 1;
    randomFrame = rand();
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, randomFrame & 0x1f);
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 64;
    self->collisionShape = &g_pohCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->entityCollision = 0;
    self->onEntity = 0;
    self->airborne = 0;
    self->groundEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->goalHeading = self->rotation.heading;
    data->status = 2;
    if (self->variant == 0) {
        signal = FindAreaSignalForEntity(self, 0);
        data->areaSignal = signal;
    }
    index = self->index;
    self->headTurnData.counter = 0;
    MarkEntityCell((uint32_t)index, 0);
    result = GetEntityFloorHeight(self);
    self->position.components.y.value = (uint32_t)result << 16;
    variant = self->variant;
    ENTITY_START_STATE(self, 1);
    if (variant == 2) {
        self->step = 7;
        data->status |= POH_NO_SHADOW;
    }
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
}

/* 0x800F0084 */
void Poh_StartGrowing(Actor *self)
{
    Unit *dust;
    int random;
    uint32_t seed;
    unsigned int position;
    PohData *data = POH_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            data->status = 2;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                self->phase++;
                data->timer = 0;
            }
            break;
        case 2:
            if (++data->timer == 40) {
                PlaySoundAt(SOUND_POH_GROW, &self->position.coordinates);
                seed = NEXT_RANDOM2();
                data->countdown = (seed & 0x1f) + 60;
                ENTITY_START_STATE(self, 2);
            }
            break;
    }
    if ((g_frameCounter & 4) != 0) {
        dust = CreateCommonUnit();
        if (dust != 0) {
            dust->flags = 1;
            dust->type = 0;
            dust->spawnFlags |= 5;
            dust->variant = 3;
            random = rand();
            position = (uint16_t)self->position.components.x.parts.units + 128;
            position -= (uint16_t)random & 0xff;
            dust->position.x = position;
            random = rand();
            dust->position.y = self->position.components.y.parts.units - ((uint16_t)random & 0xff);
            random = rand();
            position = (uint16_t)self->position.components.z.parts.units + 128;
            position -= (uint16_t)random & 0xff;
            dust->position.z = position;
            random = rand();
            dust->spawn.values.spawnValue = ((uint16_t)random & 0xf) + 0xa4;
        }
    }
}

/* 0x800EC248 */
void Poh_InitVariant2(Actor *self)
{
    unsigned int index;
    int life;
    uint32_t result;
    uint32_t randomFrame;
    uint8_t modelVariant[4];
    PohData *data;
    modelVariant[0] = 2;
    data = (PohData *)&self->data;
    result = AttachEntityModelVariant(self, modelVariant);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->scale.y = 0;
    self->animation = 1;
    self->previousAnimation = 1;
    life = g_entityStats[self->type][self->statsRow].life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 64;
    self->collisionShape = &g_pohVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->entityCollision = 0;
    self->onEntity = 0;
    self->airborne = 0;
    self->groundEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->goalHeading = self->rotation.heading;
    data->status = 2;
    if (self->variant != 0) {
        modelVariant[0] = 1;
    } else {
        modelVariant[0] = 0;
    }
    data->areaSignal = FindAreaSignalForEntity(self, modelVariant[0]);
    index = self->index;
    self->headTurnData.counter = 0;
    MarkEntityCell(index, 0);
    self->acceleration.x = self->position.components.x.parts.units;
    self->acceleration.y = self->position.components.y.parts.units;
    self->acceleration.z = self->position.components.z.parts.units;
    result = GetEntityFloorHeight(self);
    self->position.components.y.value = (int16_t)result * 0x10000;
    randomFrame = rand();
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, randomFrame & 0x1f);
    ENTITY_START_STATE(self, 1);
}

/* 0x800FB1F0 */
CollisionShape g_pohVariant2CollisionShape = { -96, 96, -288, 0, -96, 96 };
