#include "entity.h"
#include "flutter_flames.h"
#include "game_macros.h"
#include "scalar_types.h"

/* 0x800EB400 */
void FlutterFireFlames_EmitParticlesBlinking(Model *self)
{
    FlutterFlameWork *flames = MODEL_FLUTTER_FLAMES(self);
    self->spawn.settings.spawnSetting2++;
    if (++flames->blinkTimer >= 32) {
        flames->blinkTimer = 0;
        self->spawn.settings.spawnSetting3 ^= 1;
    }
    FlutterFireFlames_UpdateParticles(self);
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        ENTITY_START_STATE(self, 2);
    }
}
