#include "ps1_libc.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F9158 */
void SpawnEightRisingSmokeOnFloor(Model *entity)
{
    int count = 0;
    int angle;
    unsigned int distance;
    int randomAngle;
    uint16_t z;
    Model *child;
    ResidualVector offset;
    do {
        child = CreateStageModel();
        if (child) {
            child->flags = 1;
            child->type = 3;
            child->spawnFlags |= 2;
            child->variant = 0x10;
            child->position = entity->position;
            child->position.components.y.parts.units = GetEntityFloorHeight(entity) - 10;
            randomAngle = (rand() & 0x3ff) + ANGLE_45;
            angle = entity->rotation.heading + randomAngle;
            if (rand() & 1) {
                angle ^= ANGLE_180;
            }
            child->rotation.heading = (int16_t)angle;
            MoveEntityLocal((struct EntityBody *)child, 0, 0, -1280);
            if (rand() & 1) {
                child->variant = 0x11;
                distance = (rand() & 15) | 0x20;
                offset = MakeHeadingVectorXZ((int16_t)angle, distance);
            } else {
                distance = (rand() & 31) + 48;
                offset = MakeHeadingVectorXZ((int16_t)angle, distance);
            }
            child->spawn.settings.spawnSetting = (uint16_t)offset.x >> 2;
            z = (uint16_t)offset.z;
            child->spawn.values.spawnValue2 = 0x14;
            child->spawn.settings.spawnSetting2 = z >> 2;
        }
    } while (++count < 8);
}
