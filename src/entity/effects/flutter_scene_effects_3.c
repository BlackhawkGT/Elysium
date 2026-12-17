#include "work_point.h"
#include "entity.h"
#include "flutter_scene_effects.h"
#include "game_functions.h"
#include "game_macros.h"
#include "struct_copies.h"

/* 0x800EC760 */
void ArcUntilMapCollision(Unit *self)
{
    EntityPosition position;

    self->extra.verticalSpeed += 24;
    self->position.y += (short)(self->extra.verticalSpeed >> 4);
    /* Spawn headings use a signed byte scaled to twelve-bit angles. */
    g_workPoint.parts = MakeHeadingVectorXZ((int16_t)(self->spawn.settings.spawnSetting << 8) >> 4,
                                            (signed char)self->spawn.settings.spawnSetting3);
    self->position.x += g_workPoint.parts.x;
    self->position.z += g_workPoint.parts.z;
    AdvanceSceneKeyframe(self, g_arcUntilCollisionKeyframes[self->variant],
                         g_arcUntilCollisionKeyframeSettings + self->variant * 8);
    if (++self->spawn.settings.spawnSetting2 > 16) {
        position.x.value = (uint32_t)self->position.x << 16;
        position.y.value = (uint32_t)self->position.y << 16;
        position.z.value = (uint32_t)self->position.z << 16;
        if (TestLineMapCollision(&position, &position, 0, 0x10) != 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
    if (self->spawn.settings.spawnSetting2 == 64) {
        ENTITY_START_STATE(self, 2);
    }
}
