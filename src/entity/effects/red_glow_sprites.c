#include "effect_functions.h"
#include "entity.h"

/* 0x800F2140 */
void DrawThreeRedGlowSprites(SceneObject *self)
{
    AddFlameSprite(self, 0, 16, 0xf0000000, 0x220000ff);
    AddFlameSprite(self, 32, 16, 0xf0000000, 0x220000ff);
    AddFlameSprite(self, 0, 32, 0xf0000000, 0x220000ff);
}
