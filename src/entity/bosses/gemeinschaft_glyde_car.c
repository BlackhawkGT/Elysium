#include "angles.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_allocators.h"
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

/* 0x800F233C */
void GemeinschaftGlydeCar_AimAtPlayerSide(Actor *self, uint8_t side)
{
    EntityPosition muzzlePosition;
    EntityPosition target;
    PaddedShortVector point;
    PaddedShortVector muzzle;
    GemeinschaftGlydeCarData *data;
    short angle;
    short pitch;

    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    point.x = 0;
    point.y = 0;
    point.z = 147;
    if (side == 0) {
        TransformPointByModelPart(self, 2, &point, &muzzle);
        target = g_playerEntity.position.coordinates;
        MovePositionAtHeading(&target, g_playerEntity.rotation.heading, -1024, 0, 0);
    } else {
        TransformPointByModelPart(self, 4, &point, &muzzle);
        target = g_playerEntity.position.coordinates;
        MovePositionAtHeading(&target, g_playerEntity.rotation.heading, 1024, 0, 0);
    }
    muzzlePosition.x.value = muzzle.x << 16;
    muzzlePosition.y.value = muzzle.y << 16;
    muzzlePosition.z.value = muzzle.z << 16;
    angle = GetHeadingTo(&target, &muzzlePosition);
    angle = ShortestAngleDelta12(self->rotation.heading + data->gunHeadings[side], angle);
    if ((unsigned)(angle + 8) > 16) {
        if (angle > 8) {
            data->gunHeadings[side] += 8;
        } else {
            data->gunHeadings[side] -= 8;
        }
    } else {
        data->gunHeadings[side] += angle;
    }
    point.x = 0;
    point.y = 0;
    point.z = 147;
    if (side == 0) {
        TransformPointByModelPart(self, 2, &point, &muzzle);
    } else {
        TransformPointByModelPart(self, 4, &point, &muzzle);
    }
    point.x = g_playerEntity.position.components.x.parts.units;
    point.y = g_playerEntity.position.components.y.parts.units - 120;
    point.z = g_playerEntity.position.components.z.parts.units;
    pitch = ANGLE_180 - GetPitchToShort(&muzzle.x, &point.x);
    if (side == 0) {
        data->leftGunPitch = pitch;
    } else {
        data->rightGunPitch = pitch;
    }
}

/* 0x800F4030 */
void GemeinschaftGlydeCar_EmitPartEffects(Actor *self, uint8_t partNumber, signed char side)
{
    GemeinschaftGlydeCarParts *data;
    Actor *spawnedActor;
    Model *spawnedModel;
    Unit *spawnedUnit;
    short point[3];
    short partPosition[3];
    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self)->parts;
    if (((signed char)self->parts[partNumber].display & PART_HIDDEN) == 0) {
        data->sideBurnFrames[side]--;
        if ((data->sideBurnFrames[side] & 1) != 0) {
            spawnedUnit = CreateCommonUnit();
            if (spawnedUnit != 0) {
                spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                spawnedUnit->flags = 1;
                spawnedUnit->type = 0;
                spawnedUnit->subtype = 0;
                spawnedUnit->variant = 0;
                point[0] = 0;
                point[1] = 0;
                point[2] = 0;
                TransformPointByModelPart(self, partNumber, point, partPosition);
                NEXT_RANDOM2();
                spawnedUnit->position.x = partPosition[0] + (((g_randomSeed & 0xff) - 128) * 384 >> 8);
                NEXT_RANDOM2();
                spawnedUnit->position.y = partPosition[1] + (((g_randomSeed & 0xff) - 128) * 384 >> 8);
                NEXT_RANDOM2();
                spawnedUnit->position.z = partPosition[2] + (((g_randomSeed & 0xff) - 128) * 384 >> 8);
                spawnedUnit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
            }
        }
        if (data->sideBurnFrames[side] == 0) {
            self->parts[partNumber].display = (signed char)self->parts[partNumber].display | PART_HIDDEN;
            self->parts[partNumber + 1].display = (signed char)self->parts[partNumber + 1].display | PART_HIDDEN;
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->spawnFlags |= 2;
                spawnedModel->flags = 1;
                spawnedModel->type = 7;
                spawnedModel->subtype = 0;
                spawnedModel->variant = 0;
                point[0] = 0;
                point[1] = 0;
                point[2] = 0;
                TransformPointByModelPart(self, partNumber, point, partPosition);
                spawnedModel->position.components.x.parts.units = partPosition[0];
                spawnedModel->position.components.y.parts.units = partPosition[1];
                spawnedModel->position.components.z.parts.units = partPosition[2];
                spawnedModel->spawn.values.spawnValue = 0x7f;
                spawnedModel->spawn.values.spawnValue2 = 0;
            }
            spawnedModel = CreateStageModel();
            if (spawnedModel != 0) {
                ((GemeinschaftGlydeCarSmokeSlots *)data)->smoke[4 + side] = spawnedModel;
                spawnedModel->flags = 1;
                spawnedModel->type = 3;
                spawnedModel->subtype = 0;
                spawnedModel->variant = 0x15;
                spawnedModel->statsRow = 6;
                spawnedModel->position.components.x.value = 0;
                spawnedModel->position.components.y.value = 0xffc0;
                spawnedModel->position.components.z.value = 0;
                spawnedModel->spawn.settings.spawnSetting = 0;
                spawnedModel->spawn.settings.spawnSetting2 = 0;
                spawnedModel->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(spawnedModel)->owner = (EntityBody *)self;
            }
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0x2d;
                spawnedActor->subtype = 0;
                spawnedActor->variant = 0x41;
                spawnedActor->statsRow = 6;
                spawnedActor->rotation.heading = g_glydeCarDebrisHeadings[side];
                spawnedActor->spawnFlags |= 2;
                point[0] = 0;
                point[1] = -112;
                point[2] = -112;
                TransformPointByModelPart(self, partNumber, point, partPosition);
                spawnedActor->position.components.x.value = (partPosition[0] + g_glydeCarDebrisShifts[side * 2]) << 16;
                spawnedActor->position.components.y.value = partPosition[1] << 16;
                spawnedActor->position.components.z.value = (partPosition[2] + g_glydeCarDebrisShifts[side * 2 + 1])
                                                            << 16;
                spawnedActor->velocity.y = -g_glydeCarDebrisSpeeds[side * 2];
                spawnedActor->velocity.z = -g_glydeCarDebrisSpeeds[side * 2 + 1];
                spawnedActor->spawn.settings.spawnSetting = 0;
                spawnedActor->spawn.settings.spawnSetting2 = 0;
                spawnedActor->spawn.values.spawnValue2 = 0;
            }
            PlaySoundAt(g_glydeCarBreakSounds[NEXT_RANDOM2() & 3], &self->position.coordinates);
        }
    }
}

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

/* 0x800EAFB4 */
void GemeinschaftGlydeCar_TrainScenes_DoNothing(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAFBC */
void GemeinschaftGlydeCar_TrainScenes_DoNothing2(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAFC4 */
void GemeinschaftGlydeCar_TrainScenes_DoNothing3(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAFCC */
void GemeinschaftGlydeCar_TrainScenes_DoNothing4(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAFD4 */
void GemeinschaftGlydeCar_TrainScenes_DoNothing5(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAFDC */
void GemeinschaftGlydeCar_TrainScenes_DoNothing6(Actor *self, void *data, EventScene *scene)
{
}

uint16_t g_glydeCarPart7DebrisHeadings[4] = {
    0,
    1536,
    1024,
    512,
};

/* 0x800FD7AC */
int16_t g_glydeCarPart7DebrisShifts[8] = { 192, 176, -192, 176, 0, 176, 192, 176 };
