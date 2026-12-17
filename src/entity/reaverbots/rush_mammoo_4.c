#include "ps1_libgte.h"
#include "angles.h"
#include "audio_state.h"
#include "drill_bon.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800F3C94 */
/* Both spawns start from g_workPoint. */
void RushMammoo_LobProjectileAtPlayer(Actor *self)
{
    Model *spawnedModel;
    RushMammooData *data;
    Unit *spawnedUnit;
    struct {
        EntityPosition start;
        int32_t startPad;
        EntityPosition target;
        int32_t targetPad;
    } points;
    int partIndex;
    data = (RushMammooData *)&self->data;
    spawnedModel = CreateStageModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->type = 0x20;
        spawnedModel->spawnFlags |= 2;
        spawnedModel->variant = NEXT_RANDOM2() & 1;
        if (data->status & RUSH_MAMMOO_LIFE_LOW) {
            partIndex = 2;
        } else {
            partIndex = 3;
        }
        GetPointAlongModelPart(self, partIndex, 256, &g_workPoint);
        spawnedModel->position.components.x.value = points.start.x.value = g_workPoint.parts.x << 16;
        spawnedModel->position.components.y.value = points.start.y.value = g_workPoint.parts.y << 16;
        spawnedModel->position.components.z.value = points.start.z.value = g_workPoint.parts.z << 16;
        points.target.x.value = g_player.position.components.x.value;
        points.target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
        points.target.z.value = g_player.position.components.z.value;
        if (self->engineFlags & ENGINE_OUT_OF_VIEW) {
            if (data->status & RUSH_MAMMOO_LIFE_LOW) {
                points.target.x.parts.units += 512 - (NEXT_RANDOM2() & 0x3ff);
                points.target.y.parts.units += 256 - ((g_randomSeed >> 10) & 0x1ff);
                points.target.z.parts.units += 512 - ((g_randomSeed >> 19) & 0x3ff);
            } else {
                points.target.x.parts.units += 256 - (NEXT_RANDOM2() & 0x1ff);
                points.target.y.parts.units += 128 - ((g_randomSeed >> 9) & 0xff);
                points.target.z.parts.units += 256 - ((g_randomSeed >> 17) & 0x1ff);
            }
        } else {
            if (data->status & RUSH_MAMMOO_LIFE_LOW) {
                points.target.x.parts.units += 512 - (NEXT_RANDOM2() & 0x3ff);
                points.target.y.parts.units += 128 - ((g_randomSeed >> 10) & 0xff);
                points.target.z.parts.units += 512 - ((g_randomSeed >> 18) & 0x3ff);
            } else {
                points.target.x.parts.units += 128 - (NEXT_RANDOM2() & 0xff);
                points.target.y.parts.units += 64 - ((g_randomSeed >> 8) & 0x7f);
                points.target.z.parts.units += 128 - ((g_randomSeed >> 15) & 0xff);
            }
        }
        if (data->status & RUSH_MAMMOO_LIFE_LOW) {
            spawnedModel->velocity.y = CalcArcSpeedY(&points.start, &points.target, 1536, 0, -1);
            spawnedModel->velocity.z = -1536;
            spawnedModel->scale.x = spawnedModel->scale.y = spawnedModel->scale.z = (NEXT_RANDOM2() & 0x3ff) + 4096;
        } else {
            spawnedModel->velocity.y = CalcArcSpeedY(&points.start, &points.target, 1920, 0, -1);
            spawnedModel->velocity.z = -1920;
            spawnedModel->scale.x = spawnedModel->scale.y = spawnedModel->scale.z = (NEXT_RANDOM2() & 0x1ff) + 4096;
        }
        spawnedModel->acceleration.y = 0;
        spawnedModel->rotation.heading = GetHeadingTo(&points.target, &points.start);
        spawnedModel->spawn.settings.spawnSetting = 1;
        spawnedModel->spawn.settings.spawnSetting2 = g_entityStats[self->type][1].attackDamage;
    }
    spawnedUnit = CreateCommonUnit();
    if (spawnedUnit != 0) {
        spawnedUnit->flags = 1;
        spawnedUnit->type = 0;
        spawnedUnit->spawnFlags |= 5;
        spawnedUnit->variant = 3;
        spawnedUnit->position.x = g_workPoint.parts.x;
        spawnedUnit->position.y = g_workPoint.parts.y;
        spawnedUnit->position.z = g_workPoint.parts.z;
        spawnedUnit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 0x80;
    }
}

/* 0x800F454C */
uint32_t RushMammoo_GetGroundPitch(Actor *self, int searchFloor)
{
    int dist;
    FloorSpot backFloor;
    FloorSpot frontFloor;
    EntityPosition spot;
    int sine;
    int cosine;
    uint32_t slope;
    int dx;
    int dz;
    int angle;
    angle = self->rotation.heading & ANGLE_MASK;
    sine = rcossin_tbl[angle * 2];
    cosine = (rcossin_tbl + 1)[angle * 2];
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    backFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    backFloor.x = spot.x.value >> 16;
    backFloor.z = spot.z.value >> 16;
    /* The second sample looks the other way. */
    sine = -sine;
    cosine = -cosine;
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    frontFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    frontFloor.x = spot.x.value >> 16;
    frontFloor.z = spot.z.value >> 16;
    if (self->airborne != 0) {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 255)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 255)
            frontFloor.y = self->position.components.y.parts.units;
    } else {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 510)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 510)
            frontFloor.y = self->position.components.y.parts.units;
    }
    slope = 0;
    dx = backFloor.x - frontFloor.x;
    dz = backFloor.z - frontFloor.z;
    dist = SquareRoot0(dx * dx + dz * dz);
    dx = backFloor.y;
    dz = frontFloor.y;
    if (dx > dz)
        slope = ratan2(dx - dz, dist);
    if (dx < dz)
        slope = -ratan2(dz - dx, dist);
    slope &= 0xffff;
    /* needsFloorHeight is never set here, so it holds whatever was on the stack. */
    if (backFloor.needsFloorHeight)
        slope |= 0x80000000;
    return slope;
}

/* 0x800F4794 */
uint32_t RushMammoo_GetGroundRoll(Actor *self, int searchFloor)
{
    int dist;
    FloorSpot backFloor;
    FloorSpot frontFloor;
    EntityPosition spot;
    int sine;
    int cosine;
    uint32_t slope;
    int dx;
    int dz;
    int angle;
    slope = self->rotation.heading + ANGLE_270;
    angle = slope & ANGLE_MASK;
    sine = rcossin_tbl[angle * 2];
    cosine = (rcossin_tbl + 1)[angle * 2];
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    backFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    backFloor.x = spot.x.value >> 16;
    backFloor.z = spot.z.value >> 16;
    /* The second sample looks the other way. */
    sine = -sine;
    cosine = -cosine;
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    frontFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    frontFloor.x = spot.x.value >> 16;
    frontFloor.z = spot.z.value >> 16;
    if (self->airborne != 0) {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 255)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 255)
            frontFloor.y = self->position.components.y.parts.units;
    } else {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 510)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 510)
            frontFloor.y = self->position.components.y.parts.units;
    }
    slope = 0;
    dx = backFloor.x - frontFloor.x;
    dz = backFloor.z - frontFloor.z;
    dist = SquareRoot0(dx * dx + dz * dz);
    dx = backFloor.y;
    dz = frontFloor.y;
    if (dx > dz)
        slope = ratan2(dx - dz, dist);
    if (dx < dz)
        slope = -ratan2(dz - dx, dist);
    slope &= 0xffff;
    /* needsFloorHeight is never set here, so both hold whatever was on the stack. */
    if (backFloor.needsFloorHeight | frontFloor.needsFloorHeight)
        slope |= 0x80000000;
    return slope;
}
