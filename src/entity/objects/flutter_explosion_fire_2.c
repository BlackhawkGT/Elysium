#include "entity.h"
#include "flutter_fire_model.h"
#include "game_functions.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800EB014 */
void FlutterExplosionFire_PutOutAndSmoke(Model *self)
{
    Model *smoke;
    Model *spawnedModel;
    Unit *spawnedUnit;
    FlutterFireData *data;
    uint32_t randomValue;
    int x;
    int z;
    data = FLUTTER_FIRE_DATA(self);
    switch (self->phase) {
        case 0:
            if (data->smoke != 0) {
                data->smoke->spawn.settings.spawnSetting = 1;
            }
            if (data->douseSmoke != 0) {
                data->douseSmoke->spawn.settings.spawnSetting = 1;
            }
            data->frameCount = 0;
            self->phase++;
        case 1:
            data->frameCount++;
            if ((data->frameCount & 1) != 0) {
                spawnedUnit = CreateStageUnit();
                if (spawnedUnit != 0) {
                    spawnedUnit->flags = 1;
                    spawnedUnit->type = 0x12;
                    spawnedUnit->subtype = 1;
                    spawnedUnit->variant = 2;
                    x = (uint16_t)self->position.components.x.parts.units + 32;
                    randomValue = NEXT_RANDOM_SEED2(g_randomSeed);
                    spawnedUnit->position.x = x - ((uint16_t)randomValue & 0x3f);
                    spawnedUnit->position.y =
                        self->position.components.y.parts.units - ((uint16_t)(randomValue >> 6) & 7);
                    z = (uint16_t)self->position.components.z.parts.units + 32;
                    g_randomSeed = randomValue;
                    spawnedUnit->position.z = z - ((uint16_t)(randomValue >> 9) & 0x3f);
                }
                self->subPhase++;
            }
            if (self->subPhase >= 3) {
                spawnedModel = CreateCommonModel();
                data->smoke = spawnedModel;
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    data->smoke->type = 0x14;
                    data->smoke->spawnFlags |= 4;
                    smoke = data->smoke;
                    smoke->position = self->position;
                }
                self->phase++;
                data->frameCount = 0;
            }
            break;
        case 2:
            data->frameCount++;
            if (data->frameCount < 464) {
                return;
            }
            data->smoke->subPhase++;
            RemoveModel(self);
            break;
    }
}
