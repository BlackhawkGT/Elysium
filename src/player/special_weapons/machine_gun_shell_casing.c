#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "machine_gun_shell_casing_states.h"
#include "models_misc.h"
#include "player.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"

/* 0x8010A9C8 */
void MachineGunShellCasing_FallAndBounce(Model *self, EffectModelData *state)
{
    unsigned flags;
    int timeLeft;
    EntityPosition *position = &self->position.coordinates;
    self->previousPosition = *position;
    timeLeft = state->extra.shell.timeLeft - 1;
    state->extra.shell.timeLeft = timeLeft;
    if ((short)timeLeft) {
        self->velocity.y += 64;
        MovePositionByRotation(position, &self->rotation, self->velocity.x, self->velocity.y, self->velocity.z);
        if (TestEntityMapCollision(self) < 0) {
            flags = MoveEntityWithMapCollision((struct EntityBody *)self);
            if (flags & COLLISION_WALL)
                self->velocity.x = -self->velocity.x;
            if (flags & (COLLISION_FLOOR | COLLISION_CEILING))
                self->velocity.y = -self->velocity.y >> 1;
            ReflectAnglesOnCollision(&self->rotation, flags);
            if (!state->extra.shell.size) {
                PlaySoundAt(SOUND_SHELL_CASING_BOUNCE, position);
                state->extra.shell.size = 4;
            }
        }
        if (state->extra.shell.size)
            --state->extra.shell.size;
        DrawMachineGunShellCasing(self, state);
        return;
    }
    RemoveModel(self);
}

/* 0x8010A900 */
void MachineGunShellCasing_Init(Model *self, EffectModelData *data)
{
    short heading;
    Player *player = &g_player;
    uint32_t randomValue;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.components.x.value = player->partPositions[4].x * 65536;
    self->position.components.y.value = player->partPositions[4].y * 65536;
    self->position.components.z.value = player->partPositions[4].z * 65536;
    self->rotation.pitch = 0;
    randomValue = NEXT_RANDOM2();
    heading = (randomValue & 0x3ff) + (uint16_t)player->rotation.heading;
    self->rotation.heading = heading - ANGLE_45;
    self->rotation.roll = 0;
    self->collisionShape = &g_shellCasingCollisionShape;
    data->extra.shell.timeLeft = 16;
    randomValue = NEXT_RANDOM2();
    data->extra.shell.spin = randomValue & 0xfff;
    data->extra.shell.size = 0;
    self->state++;
}

/* 0x8010A8C4 */
void UpdateMachineGunShellCasing(Model *self)
{
    g_machineGunShellCasingStates[self->state](self, EFFECT_MODEL_DATA(self));
}

/* 0x8010AB24 */
void DrawMachineGunShellCasing(Model *self, EffectModelData *data)
{
    int *packet = g_nextEffectPacket;
    unsigned z;
    int count, angle;
    packet[1] = 0x2c808080;
    packet[2] = (uint16_t)self->position.components.x.parts.units |
                ((uint32_t)(int32_t)self->position.components.y.parts.units << 16);
    z = (uint16_t)self->position.components.z.parts.units;
    packet[4] = z;
    packet[3] = 0x7d90a0c0;
    packet[5] = 0x002fa0c8;
    packet[7] = 0xa8c0;
    packet[9] = 0xa8c8;
    count = data->extra.rimblemenjiCore.targetX;
    angle = data->extra.rimblemenjiCore.targetY;
    packet[8] = 0;
    packet[6] = ((uint32_t)(count * 1536 + angle) << 16) | 6;
    g_nextEffectPacket += 10;
}
