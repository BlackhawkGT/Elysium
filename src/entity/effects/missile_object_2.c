#include "entity.h"
#include "game_functions.h"
#include "missile_object_functions.h"
#include "small_actors.h"
#include "struct_copies.h"
#include "entity_model_parts.h"

/* 0x800F3040 */
void *GetModelPartXZ(void *out, SceneObject *object, struct SpinningMissileData *work)
{
    EffectPosition pos;
    PartPosition *slot;
    if (object->variant >> 4)
        slot = GetModelPartPosition(*(void **)&work->owner, 3);
    else
        slot = GetModelPartPosition(*(void **)&work->owner, 6);
    pos.x = (uint32_t)(int)slot->x << 16;
    pos.y = 0;
    pos.z = (uint32_t)(int)slot->z << 16;
    *(EffectPosition *)out = pos;
    return out;
}
