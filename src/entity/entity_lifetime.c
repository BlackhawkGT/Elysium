#include "entity_model_parts.h"
#include "entity.h"
#include "entity_lifetime_functions.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "scalar_types.h"

/* 0x8003EB24 */
void RemoveModel(void *object)
{
    unsigned index = (unsigned)(((uint8_t *)object - (uint8_t *)g_models) / sizeof(Model));
    (*g_modelReleaseMasks[index >> 5]) |= POOL_SLOT_BIT(index & 31);
    *(uint8_t *)object = 0;
}

/* 0x8003EB78 */
void RemoveUnit(void *object)
{
    unsigned index = (unsigned)(((uint8_t *)object - (uint8_t *)g_units) / sizeof(Unit));
    (*g_unitReleaseMasks[index >> 5]) |= POOL_SLOT_BIT(index & 31);
    *(uint8_t *)object = 0;
}

/* 0x8003EAA8 */
void RemoveEffect(void *object)
{
    unsigned index = (unsigned)(((uint8_t *)object - (uint8_t *)g_effects) / sizeof(Effect));
    g_effectReleaseMask |= POOL_SLOT_BIT(index);
    *(uint8_t *)object = 0;
}

/* 0x8003EBCC */
void RemoveSmallEntity(void *object)
{
    unsigned index = (unsigned)(((uint8_t *)object - (uint8_t *)g_smallEntities) / sizeof(SmallEntity));
    g_smallEntityReleaseMask |= POOL_SLOT_BIT(index);
    *(uint8_t *)object = 0;
}

/* 0x8003EA48 */
void RemoveActor(void *object)
{
    unsigned index = (unsigned)(((uint8_t *)object - (uint8_t *)g_actors) / sizeof(Actor));
    g_actorReleaseMask |= POOL_SLOT_BIT(index);
    ((Actor *)object)->flags = 0;
    FreeModelPartGroups(object);
}

/* 0x8003EADC */
void RemoveObject(void *object)
{
    unsigned index = ((uintptr_t)object - (uintptr_t)&g_objects) / sizeof(SceneObject);
    g_objectReleaseMask |= POOL_SLOT_BIT(index);
    ((SceneObject *)object)->flags = 0;
}

/* 0x8003EC00 */
void FreeRemovedEntities(void)
{
    g_actorLiveMask ^= g_actorReleaseMask;
    g_actorReleaseMask = 0;
    g_effectLiveMask ^= g_effectReleaseMask;
    g_effectReleaseMask = 0;
    g_objectLiveMask ^= g_objectReleaseMask;
    g_objectReleaseMask = 0;
    g_modelLiveMask ^= g_modelReleaseMask;
    g_modelReleaseMask = 0;
    g_modelLiveMaskHigh ^= g_modelReleaseMaskHigh;
    g_modelReleaseMaskHigh = 0;
    g_unitLiveMask[0] ^= g_unitReleaseMask;
    g_unitReleaseMask = 0;
    g_unitLiveMask[1] ^= g_unitReleaseMaskHigh;
    g_unitReleaseMaskHigh = 0;
    g_smallEntityLiveMask ^= g_smallEntityReleaseMask;
    g_smallEntityReleaseMask = 0;
}

/* 0x8003ED28 */
int ReserveModelPartGroups(Actor *object, int count)
{
    int i;
    uint8_t *slot;
    uint32_t mask;
    int remaining = count;
    if (!remaining)
        return 0;
    mask = g_usedModelPartGroups;
    for (i = 0; i < 32; ++i) {
        if ((int32_t)(mask << i) >= 0) {
            uint32_t bit = POOL_SLOT_BIT(i);
            --remaining;
            g_usedModelPartGroups |= bit;
            object->partGroups |= bit;
            slot = ((uint8_t *)g_modelPartGroups + i * sizeof(ModelPartGroup));
            *(uint16_t *)&((ModelPartGroup *)slot)->positions[0].blend = 0x4210;
            *(uint16_t *)&((ModelPartGroup *)slot)->positions[1].blend = 0x4210;
            *(uint16_t *)&((ModelPartGroup *)slot)->positions[2].blend = 0x4210;
            *(uint16_t *)&((ModelPartGroup *)slot)->positions[3].blend = 0x4210;
            if (!remaining) {
                object->lastModelPartGroup = slot;
                return 1;
            }
            mask = g_usedModelPartGroups;
        }
    }
    /* This write to an invalid address crashes the game on purpose once no groups are left. */
    *(uint32_t *)(uintptr_t)0x84111111 = 0;
    return 0;
}
