#ifndef MML2_GAME_MACROS_H
#define MML2_GAME_MACROS_H

#include "work_point.h"

#include "player_struct.h"
#include "trig_table.h"
#include "struct_copies.h"
#include "effect_sprite.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "scalar_types.h"

#define g_sharedWorkHalves ((uint16_t(*)[2])FAST_MEMORY(0x1F8000F0))
#define CONDITIONAL_DISPATCH(name, resource, loadedSlot, unloadedSlot) \
    void name(StageEventState *state)                                  \
    {                                                                  \
        uint8_t value;                                                 \
        if (state->step == 0) {                                        \
            if (IsGameFlagSet(resource)) {                             \
                SpawnTriggerGroup(loadedSlot);                         \
                value = state->step;                                   \
                state->step = (uint8_t)(value + 1);                    \
                return;                                                \
            }                                                          \
            SpawnTriggerGroup(unloadedSlot);                           \
            value = state->step;                                       \
            state->step = (uint8_t)(value + 1);                        \
        }                                                              \
    }
#define MODEL_FIELDS(q, p, verticalOffset, c, e)                                                 \
    ((Model *)(q))->flags = 1;                                                                   \
    ((Model *)(q))->type = 7;                                                                    \
    ((Model *)(q))->variant = 0;                                                                 \
    ((Model *)(q))->spawnFlags |= 2;                                                             \
    *(uint16_t *)&((Model *)(q))->position.components.x.parts.units =                            \
        *(uint16_t *)&((EntityBody *)(p))->position.components.x.parts.units;                    \
    *(uint16_t *)&((Model *)(q))->position.components.y.parts.units =                            \
        *(uint16_t *)&((EntityBody *)(p))->position.components.y.parts.units + (verticalOffset); \
    *(uint16_t *)&((Model *)(q))->position.components.z.parts.units =                            \
        *(uint16_t *)&((EntityBody *)(p))->position.components.z.parts.units;                    \
    *(uint16_t *)&((Model *)(q))->spawn.settings.spawnSetting = (c);                             \
    *(uint16_t *)&((Model *)(q))->spawn.settings.spawnSetting3 = (e)
#define POOL_SLOT_BIT(i) (0x80000000u >> (i))
#define g_playerPosXUnsigned (*(uint32_t *)&g_playerPosX)
#define g_playerHeadingUnsigned (*(uint16_t *)&(g_player.rotation.heading))
#define g_mapScaleShift (*(uint8_t *)FAST_MEMORY(0x1F8000B5))
#define g_drawBufferIndex (*(uint8_t *)FAST_MEMORY(0x1F800004))
#define g_loadedMessages ((uint8_t *)FILE_MEMORY(0x8010C000))

#ifndef offsetof
#define offsetof(type, member) ((uint32_t) & ((type *)0)->member)
#endif

#define g_ticksPerFrame (*(uint8_t *)FAST_MEMORY(0x1F800005))
#define g_mapBufferIndex (*(uint8_t *)FAST_MEMORY(0x1F80000D))
#define g_mapFileBuffer0 ((uint8_t *)FILE_MEMORY(0x80154800))
#define g_mapFileBuffer1 ((uint8_t *)FILE_MEMORY(0x80178800))

/* Speeds a spin up by acceleration, then turns angle by the new speed. */
#define ACCELERATE_SPIN(angle, speed, acceleration) \
    do {                                            \
        (speed) += (acceleration);                  \
        (angle) += (speed);                         \
    } while (0)

/* Widens a 5-bit color channel to 8 bits. The top five bits come from high, the bottom three from low (the channel's
   own top bits, shifted down). */
#define EXPAND_TO_8_BITS(low, high) ((uint8_t)((low) & 7 | (high) & ~7))

#endif
