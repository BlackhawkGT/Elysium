#include "callbacks_entity.h"
#include "drache_ships.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_car_debris.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_sparks.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800F4480 */
void GemeinschaftGlydeCar_EmitPart7Effects(Actor *self)
{
    GemeinschaftGlydeCarParts *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self)->parts;
    Actor *spawnedActor;
    Model *spawnedModel;
    Unit *spawnedUnit;
    struct {
        PaddedShortVector point, partPosition;
    } points;
    signed char i;
    if (g_frameCounter & 1) {
        spawnedUnit = CreateCommonUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 0;
            spawnedUnit->subtype = 0;
            spawnedUnit->variant = 0;
            spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            points.point.x = 0;
            points.point.y = 0;
            points.point.z = 0;
            TransformPointByModelPart(self, 7, &points.point, &points.partPosition);
            NEXT_RANDOM2();
            spawnedUnit->position.x = (((g_randomSeed & 0xff) - 128) * 384 >> 8) + points.partPosition.x;
            NEXT_RANDOM2();
            spawnedUnit->position.y = (((g_randomSeed & 0xff) - 128) * 384 >> 8) + points.partPosition.y;
            NEXT_RANDOM2();
            spawnedUnit->position.z = (((g_randomSeed & 0xff) - 128) * 384 >> 8) + points.partPosition.z;
            spawnedUnit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
        }
    }
    if (!((*(signed char *)&self->parts[7].display) & PART_HIDDEN)) {
        switch (--data->wreckFrames) {
            case 0:
                *(signed char *)&self->parts[7].display |= PART_HIDDEN;
                spawnedModel = CreateCommonModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 7;
                    spawnedModel->subtype = 0;
                    spawnedModel->variant = 0;
                    spawnedModel->spawnFlags |= 2;
                    points.point.x = 0;
                    points.point.y = 0;
                    points.point.z = 0;
                    TransformPointByModelPart(self, 7, &points.point, &points.partPosition);
                    spawnedModel->position.components.x.parts.units = points.partPosition.x;
                    spawnedModel->position.components.y.parts.units = points.partPosition.y;
                    spawnedModel->position.components.z.parts.units = points.partPosition.z;
                    spawnedModel->spawn.values.spawnValue = 0x7f;
                    spawnedModel->spawn.values.spawnValue2 = 0;
                }
                spawnedModel = CreateStageModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 3;
                    spawnedModel->subtype = 0;
                    spawnedModel->variant = 0x15;
                    spawnedModel->statsRow = 7;
                    spawnedModel->position.components.x.value = 0;
                    spawnedModel->position.components.y.value = 0;
                    spawnedModel->position.components.z.value = 0;
                    spawnedModel->spawn.settings.spawnSetting = 0;
                    spawnedModel->spawn.settings.spawnSetting2 = 0;
                    spawnedModel->spawn.values.spawnValue2 = 0;
                    FLYING_SMOKE_DATA(spawnedModel)->owner = (EntityBody *)self;
                }
                for (i = 0; i < 4; i++) {
                    spawnedActor = CreateActor();
                    if (spawnedActor != 0) {
                        spawnedActor->flags = 1;
                        spawnedActor->type = 0x2d;
                        spawnedActor->subtype = 0;
                        spawnedActor->variant = 0x41;
                        spawnedActor->statsRow = 6;
                        spawnedActor->rotation.heading = g_glydeCarPart7DebrisHeadings[i];
                        spawnedActor->spawnFlags |= 2;
                        points.point.x = 0;
                        points.point.y = -112;
                        points.point.z = -112;
                        TransformPointByModelPart(self, 7, &points.point, &points.partPosition);
                        spawnedActor->position.components.x.value =
                            (points.partPosition.x + g_glydeCarPart7DebrisShifts[i * 2]) << 16;
                        spawnedActor->position.components.y.value = points.partPosition.y << 16;
                        spawnedActor->position.components.z.value =
                            (points.partPosition.z + g_glydeCarPart7DebrisShifts[i * 2 + 1]) << 16;
                        spawnedActor->velocity.y = -g_glydeCarPart7DebrisSpeeds[i * 2];
                        spawnedActor->velocity.z = -g_glydeCarPart7DebrisSpeeds[i * 2 + 1];
                        spawnedActor->spawn.settings.spawnSetting = 0;
                        spawnedActor->spawn.settings.spawnSetting2 = 0;
                        *(int16_t *)&spawnedActor->spawn.settings.spawnSetting3 = 0;
                    }
                }
                break;
        }
    } else if ((g_frameCounter & 3) == 0) {
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->type = 7;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0;
            points.point.x = 0;
            points.point.y = -686;
            points.point.z = 0;
            TransformPointByModelPart(self, 7, &points.point, &points.partPosition);
            NEXT_RANDOM2();
            spawnedModel->position.components.x.parts.units =
                (((g_randomSeed & 0xff) - 128) * 384 >> 8) + points.partPosition.x;
            NEXT_RANDOM2();
            spawnedModel->position.components.y.parts.units =
                points.partPosition.y + (((g_randomSeed & 0xff) - 128) * 384 >> 8);
            NEXT_RANDOM2();
            spawnedModel->position.components.z.parts.units =
                (((g_randomSeed & 0xff) - 128) * 384 >> 8) + points.partPosition.z;
            spawnedModel->spawn.values.spawnValue = 0x7f;
            spawnedModel->spawn.values.spawnValue2 = 0;
        }
    }
}

uint16_t g_glydeCarPart7DebrisHeadings[4] = {
    0,
    1536,
    1024,
    512,
};

/* 0x800FD7AC */
int16_t g_glydeCarPart7DebrisShifts[8] = { 192, 176, -192, 176, 0, 176, 192, 176 };
