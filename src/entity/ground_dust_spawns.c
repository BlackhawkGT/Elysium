#include "entity.h"
#include "game_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "ground_dust_spawns.h"
#include "entity_allocators.h"

/* 0x80045D90 */
void SpawnSmokePuffVariant5At(int spawnX, int spawnY, int spawnZ, int unused)
{
    Unit *puff;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->spawnFlags = puff->spawnFlags | 2;
        puff->type = 0;
        puff->position.x = spawnX;
        puff->variant = 5;
        puff->position.y = spawnY;
        puff->position.z = spawnZ;
        puff->spawn.values.spawnValue = 0x80;
    }
}

/* 0x80045EF0 */
void SpawnEffectUnitByKind(int spawnX, int spawnY, int spawnZ, int kind)
{
    Unit *effect;
    uint32_t random;
    uint32_t *settings;
    switch (kind) {
        case 0:
            effect = CreateStageUnit();
            if (effect != 0) {
                settings = &effect->spawn.spawnSettings;
                effect->flags = 1;
                effect->type = 1;
                effect->variant = 0;
                effect->spawnFlags = effect->spawnFlags | 2;
                effect->position.x = spawnX;
                effect->position.y = spawnY;
                effect->position.z = spawnZ;
                random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
                g_randomSeed = random;
                effect->extra.heading = (short)((random & 0x1f) << 7);
                *settings = 0xff409000;
            }
            break;
        case 1:
        case 4:
            effect = CreateCommonUnit();
            if (effect != 0) {
                effect->flags = 3;
                effect->variant = 6;
                effect->type = 0;
                effect->spawnFlags = effect->spawnFlags | 2;
                effect->position.x = spawnX;
                effect->position.y = spawnY;
                effect->position.z = spawnZ;
                effect->spawn.values.spawnValue = 0x80;
                return;
            }
            break;
        case 2:
        case 3:
            break;
    }
}

/* 0x80045E08 */
void SpawnGroundEffectFromSettings(int spawnX, int spawnY, int spawnZ, int kind)
{
    uint32_t random;
    uint32_t settings = g_effectUnitSpawnSettings[kind];
    Unit *effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 1;
        effect->variant = 0;
        effect->spawnFlags |= 2;
        effect->position.x = spawnX;
        effect->position.y = spawnY;
        effect->position.z = spawnZ;
        random = g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        effect->extra.heading = (random & 0x1ff) << 2;
        *(uint32_t *)&effect->spawn = settings;
        random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
        if (random & 1) {
            effect->spawn.settings.spawnSetting4 = 0;
        }
    }
}
