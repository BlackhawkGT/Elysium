#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800E978C */
void Juraid_SpawnDustAlongPart(Actor *self)
{
    PartPosition *partPosition;
    Unit *unit;
    int selfX;
    int selfZ;
    int randomStep;
    int alongX;
    int alongZ;
    uint32_t seed;
    partPosition = GetModelPartPosition(self, 8);
    seed = (((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    g_randomSeed = seed;
    randomStep = (uint16_t)seed % 5 - 3;
    selfX = self->position.components.x.parts.units;
    selfZ = self->position.components.z.parts.units;
    alongX = (partPosition->x - selfX >> 4) * randomStep;
    alongZ = (partPosition->z - selfZ >> 4) * randomStep;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0;
        unit->spawnFlags |= 2;
        unit->variant = 3;
        unit->position.x = (short)(selfX + alongX);
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = (short)(selfZ + alongZ);
        unit->spawn.values.spawnValue = 0x80;
    }
    g_randomSeed = (((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    if ((g_randomSeed & 3) == 0) {
        SpawnEffectUnitByKind(selfX + alongX, self->position.components.y.parts.units, selfZ + alongZ,
                              GetMapCellZone(&self->position.coordinates));
    }
}
