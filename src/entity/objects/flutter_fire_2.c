#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire_model.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"

#define ahead (*(ResidualVector *)FAST_MEMORY(0x1F800128))

/* 0x800EA3CC */
void FlutterFire_PutOut(Model *self)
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
            PlaySoundAt(SOUND_FIRE_PUT_OUT, &self->position.coordinates);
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

/* 0x800EB23C */
void FlutterFire_AddFrontHitSphere(Model *self)
{
    HitRecord *hitResult = &FLUTTER_FIRE_DATA(self)->hit;
    hitResult->x = self->previousPosition.x.parts.units;
    hitResult->z = self->previousPosition.z.parts.units;
    hitResult->flags = 0;
    ahead = MakeHeadingVectorXZ(self->rotation.heading, 32);
    g_workPoint.parts.x = self->position.components.x.parts.units + ahead.x;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units + ahead.z;
    AddHitSphere(&g_workPoint.parts.x, hitResult, (uint32_t)self->index << 24 | 0x400010,
                 self->spawn.settings.spawnSetting2 | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
}
