#include "angles.h"
#include "audio_state.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gemeinschaft_janfoden.h"
#include "models_misc.h"
#include "random.h"
#include "runtime_effect_tables.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "gemeinschaft_damage_tables.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800F0084 */
void Gemeinschaft_SpawnModelIfFewActors(Actor *self)
{
    GemeinschaftData *data;
    Model *model;
    signed char liveCount;
    signed char i;
    uint32_t liveActors;
    uint32_t random;
    short hatchPoint[4];
    short spawnPoint[4];
    liveCount = 0;
    data = (GemeinschaftData *)&self->data;
    i = 0;
    liveActors = g_actorLiveMask >> 16;
    do {
        if ((liveActors & 1 << i) != 0)
            liveCount++;
    } while (++i < 16);
    if (liveCount < 10) {
        model = CreateStageModel();
        if (model != 0) {
            model->spawnFlags |= 6;
            model->flags = 1;
            model->type = 0x24;
            model->subtype = 0;
            model->variant = 0;
            model->statsRow = 1;
            model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            hatchPoint[0] = -11;
            hatchPoint[1] = -610;
            hatchPoint[2] = 819;
            TransformPointByModelPart(self, 0, hatchPoint, spawnPoint);
            model->position.components.x.value = spawnPoint[0] << 16;
            model->position.components.y.value = spawnPoint[1] << 16;
            model->position.components.z.value = spawnPoint[2] << 16;
            if (data->spawnCount == 0) {
                data->spawnCount = 4;
                model->rotation.pitch = 0;
            } else {
                data->spawnCount--;
                random = NEXT_RANDOM2();
                model->rotation.pitch = -(random & 0xff);
            }
            model->rotation.heading = self->rotation.heading + ANGLE_225;
            random = NEXT_RANDOM2();
            data->timer = (random & 0x3f) + 120;
            PlaySoundAt(SOUND_GEMEINSCHAFT_HATCH_LAUNCH, &model->position.coordinates);
        }
    }
}

/* 0x800F0730 */
void Gemeinschaft_CalincaTundra_UpdateDamagePhase(Actor *self)
{
    short ninthOfLife;
    short thirdOfLife;
    GemeinschaftParts *parts;
    Model *spawnedModel;
    uint8_t *spawnSettings;
    Unit *spawnedUnit;
    PaddedShortVector smokePoint;
    ShortVector smokePosition;

    parts = GEMEINSCHAFT_DATA(self)->parts;
    ninthOfLife = (short)self->maxLife / 9;
    switch (parts->damagePhase) {
        case 0:
        case 2:
            if (self->life < ninthOfLife * g_gemeinschaftDamageThresholds[parts->damagePhase]) {
                parts->damagePhase++;
                return;
            }
            break;
        case 1:
        case 3:
            spawnedModel = CreateStageModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                spawnedModel->type = 3;
                spawnedModel->subtype = 0;
                spawnedModel->variant = 0x15;
                spawnedModel->statsRow = 0;
                spawnedModel->position.components.x.value = g_gemeinschaftBreakSpots[parts->damagePhase >> 1].x << 16;
                spawnedModel->position.components.y.value = g_gemeinschaftBreakSpots[parts->damagePhase >> 1].y << 16;
                spawnedModel->position.components.z.value = g_gemeinschaftBreakSpots[parts->damagePhase >> 1].z << 16;
                spawnedModel->spawn.settings.spawnSetting = 0;
                spawnedModel->spawn.settings.spawnSetting2 = 0;
                spawnedModel->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(spawnedModel)->owner = (EntityBody *)self;
                parts->breakSmoke[parts->damagePhase >> 1] = spawnedModel;
            }
            parts->damagePhase++;
            return;
        case 4:
            thirdOfLife = (short)self->maxLife / 3;
            if (self->life < thirdOfLife) {
                parts->burnFrames--;
                if (parts->burnFrames == 0) {
                    parts->damagePhase++;
                }
                if ((parts->burnFrames & 1) != 0) {
                    spawnedUnit = CreateCommonUnit();
                    if (spawnedUnit != 0) {
                        spawnedUnit->flags = 1;
                        spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                        spawnedUnit->type = 0;
                        spawnedUnit->subtype = 0;
                        spawnedUnit->variant = 0;
                        smokePoint.x = 204;
                        smokePoint.y = -495;
                        smokePoint.z = 8;
                        TransformPointByModelPart(self, 0, &smokePoint, &smokePosition);
                        spawnedUnit->position.x = (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8) + smokePosition.x;
                        spawnedUnit->position.y = (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8) + smokePosition.y;
                        spawnedUnit->position.z = (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8) + smokePosition.z;
                        spawnedUnit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
                    }
                    spawnedModel = CreateStageModel();
                    if (spawnedModel != 0) {
                        spawnedModel->flags = 1;
                        spawnedModel->type = 3;
                        spawnedModel->subtype = 0;
                        spawnedModel->variant = 0x15;
                        spawnedModel->statsRow = 8;
                        spawnedModel->position.components.x.value = ((int)(NEXT_RANDOM2() & 0x1ff) - 256) << 16;
                        spawnedModel->position.components.y.value = (-256 - (int)(NEXT_RANDOM2() & 0x3f)) << 16;
                        spawnedModel->position.components.z.value = ((NEXT_RANDOM2() & 0x1ff) - 256) << 16;
                        spawnSettings = &spawnedModel->spawn.settings.spawnSetting;
                        *spawnSettings++ = 0;
                        *spawnSettings++ = 0;
                        *(int16_t *)spawnSettings = 30;
                        *(void **)&FLYING_SMOKE_DATA(spawnedModel)->owner = self;
                        return;
                    }
                }
            }
            break;
        case 5:
            parts->breakSmoke[0]->step = 2;
            parts->breakSmoke[1]->step = 2;
            parts->damagePhase++;
            ClearGameFlag(0x582);
            self->animation = 1;
            self->parts[1].display = (signed char)self->parts[1].display | PART_HIDDEN;
            self->parts[2].display = (signed char)self->parts[2].display | PART_HIDDEN;
            break;
        case 6:
            break;
    }
}
