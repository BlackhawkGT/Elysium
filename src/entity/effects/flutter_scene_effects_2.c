#include "entity.h"
#include "flag_names.h"
#include "flutter_scene_effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "units.h"
#include "dust_start_motion.h"
#include "entity_allocators.h"

/* 0x800F0AB8 */
SpriteKeyframeSettings g_arcAndBounceKeyframeSettings[1] = { { 0x2F, 0x7CD2, 1, 0 } };

/* 0x800F0AC0 */
SpriteKeyframe g_arcAndBounceKeyframes[16] = {
    { 0x2C808080, 0, 64, 31, 95, 1, 0, 0, 0 },    { 0x2C808080, 32, 64, 63, 95, 1, 0, 0, 0 },
    { 0x2C808080, 64, 64, 95, 95, 1, 0, 0, 0 },   { 0x2C808080, 96, 64, 127, 95, 1, 0, 0, 0 },
    { 0x2C808080, 128, 64, 159, 95, 1, 0, 0, 0 }, { 0x2C808080, 160, 64, 191, 95, 1, 0, 0, 0 },
    { 0x2C808080, 192, 64, 223, 95, 1, 0, 0, 0 }, { 0x2C808080, 224, 64, 255, 95, 1, 0x80, 0, 0 },
};

/* 0x800EC938 */
void ArcAndBounceOffMap(Unit *self)
{
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);
    Unit *dust;
    int floorHeight;
    EntityPosition path[2];

    switch (self->phase) {
        case 0:
            path[0].x.value = self->position.x * 65536;
            path[0].y.value = self->position.y * 65536;
            path[0].z.value = self->position.z * 65536;
            self->extra.verticalSpeed += 12;
            g_workPoint.parts = MakeHeadingVectorXZ(self->spawn.values.spawnValue, 256);
            self->position.x += (short)(g_workPoint.parts.x >> 4);
            self->position.z += (short)(g_workPoint.parts.z >> 4);
            self->position.y += (short)(self->extra.verticalSpeed >> 4);
            path[1].x.value = self->position.x * 65536;
            path[1].y.value = self->position.y * 65536;
            path[1].z.value = self->position.z * 65536;
            if (TestLineMapCollision(&path[1], &path[0], &g_arcAndBounceCollisionShape, 2) != 0) {
                floorHeight = FindFloorHeightAt(&path[1], &g_arcAndBounceCollisionShape, self->extra.verticalSpeed, 2);
                if (((uint32_t)self->position.y - (uint32_t)floorHeight) < 32) {
                    self->position.y = (short)floorHeight;
                }
                self->phase++;
            }
            break;
        case 1:
            if (--data->size <= 8) {
                dust = CreateCommonUnit();
                if (dust != 0) {
                    dust->flags = 1;
                    dust->type = 0;
                    dust->spawnFlags |= 5;
                    dust->variant = 3;
                    *(DustStartMotion *)&dust->position = *(DustStartMotion *)&self->position;
                    dust->spawn.values.spawnValue = ((uint16_t)NEXT_RANDOM2() & 0xf) + 48;
                }
                ENTITY_START_STATE(self, 2);
            }
            break;
    }
    AdvanceSceneKeyframe(self, g_arcAndBounceKeyframes + self->variant * 16,
                         &g_arcAndBounceKeyframeSettings[self->variant]);
    if ((data->hit.flags & (HIT_WATER | HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        dust = CreateCommonUnit();
        if (dust != 0) {
            dust->flags = 1;
            dust->type = 0;
            dust->spawnFlags |= 5;
            dust->variant = 3;
            *(DustStartMotion *)&dust->position = *(DustStartMotion *)&self->position;
            dust->spawn.values.spawnValue = ((uint16_t)NEXT_RANDOM2() & 0xf) + 48;
        }
        ENTITY_START_STATE(self, 2);
    }
    if (++self->spawn.settings.spawnSetting3 == 128) {
        ENTITY_START_STATE(self, 2);
    }
    AddUnitHitSphereBySubtype(self);
}
