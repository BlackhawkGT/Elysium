#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "scalar_types.h"

/* 0x800F3494 */
void FadeOutScreenFlash(SceneObject *self, struct LinkedMissileData *data)
{
    uint32_t level;
    uint32_t color;
    --data->timer;
    level = (uint32_t)(int)data->timer << 5;
    if (level) {
        color = level | 0x42000000;
        EmitTexturedScreenPrimitive((level << 8) | color);
        return;
    }
    RemoveObject(self);
}
