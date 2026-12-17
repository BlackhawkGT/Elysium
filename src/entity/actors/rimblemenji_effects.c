#include "rimblemenji_effects.h"
#include "entity.h"
#include "game_functions.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800F7828 */
void Rimblemenji_SpawnEffectNearby(Actor *self, int spreadShift)
{
    Unit *effect;
    uint32_t random;
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->variant = 0;
        effect->spawnFlags |= 2;
        NEXT_RANDOM2();
        effect->position.x =
            self->position.components.x.parts.units - (short)(((g_randomSeed & 0xff) - 128u) << spreadShift);
        effect->position.y = self->position.components.y.parts.units - 128;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = random;
        effect->position.z =
            self->position.components.z.parts.units - (short)(((random >> 16 & 0xff) - 128u) << spreadShift);
        effect->spawn.values.spawnValue = 256;
    }
}
