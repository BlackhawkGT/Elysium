#include "entity_descriptor_creation.h"
#include "player_initialization.h"
#include "player_struct.h"
#include "gameplay_state.h"
#include "game_functions.h"
#include "game_globals.h"
#include "entity_allocators.h"
#include "entity_spawn.h"

/* 0x8003D3F4 */
void SpawnAreaEntities(const Descriptor *source, int mode)
{
    Unit *object;
    EntityBody *body;
    EntityBody *player;
    unsigned int type;
    while ((signed char)source->flags != -1) {
        type = source->pool;
        switch (type) {
            case SPAWN_PLAYER:
                if (!mode)
                    break;
                player = (EntityBody *)&g_player;
                player->flags = source->flags | 8;
                ((PlayerBodyHalves *)player)->bodyKind = g_gameplayState.savedPlayerBodyKind;
                ((PlayerBodyHalves *)player)->variant = g_playerBodyFileVariant;
                ENTITY_START_STATE(player, 0);
                player->spawn.spawnSettings = source->spawnSettings;
                if (mode < 0)
                    break;
                player->position.components.x.value = player->previousPosition.x.value = (uint32_t)source->position[0]
                                                                                         << 16;
                player->position.components.y.value = player->previousPosition.y.value = (uint32_t)source->position[1]
                                                                                         << 16;
                player->position.components.z.value = player->previousPosition.z.value = (uint32_t)source->position[2]
                                                                                         << 16;
                player->rotation.pitch = player->previousRotation.pitch = 0;
                player->rotation.heading = player->previousRotation.heading = source->yaw;
                player->rotation.roll = player->previousRotation.roll = 0;
                break;
            case SPAWN_ACTOR:
                body = CreateActor();
                if (!body)
                    break;
                body->flags = source->flags;
                body->spawnFlags |= source->spawnFlags;
                *(uint32_t *)&body->type = source->typeWord;
                body->spawn.spawnSettings = source->spawnSettings;
                body->position.components.x.value = body->previousPosition.x.value = (uint32_t)source->position[0]
                                                                                     << 16;
                body->position.components.y.value = body->previousPosition.y.value = (uint32_t)source->position[1]
                                                                                     << 16;
                body->position.components.z.value = body->previousPosition.z.value = (uint32_t)source->position[2]
                                                                                     << 16;
                body->rotation.pitch = body->previousRotation.pitch = 0;
                body->rotation.heading = body->previousRotation.heading = source->yaw;
                body->rotation.roll = body->previousRotation.roll = 0;
                break;
            case SPAWN_MODEL:
            case SPAWN_COMMON_MODEL:
                if (type == SPAWN_MODEL) {
                    body = CreateStageModel();
                } else {
                    body = CreateCommonModel();
                }
                if (!body)
                    break;
                body->flags = source->flags;
                body->spawnFlags |= source->spawnFlags;
                *(uint32_t *)&body->type = source->typeWord;
                body->spawn.spawnSettings = source->spawnSettings;
                body->position.components.x.value = body->previousPosition.x.value = (uint32_t)source->position[0]
                                                                                     << 16;
                body->position.components.y.value = body->previousPosition.y.value = (uint32_t)source->position[1]
                                                                                     << 16;
                body->position.components.z.value = body->previousPosition.z.value = (uint32_t)source->position[2]
                                                                                     << 16;
                body->rotation.pitch = body->previousRotation.pitch = 0;
                body->rotation.heading = body->previousRotation.heading = source->yaw;
                body->rotation.roll = body->previousRotation.roll = 0;
                break;
            case SPAWN_UNIT:
            case SPAWN_COMMON_UNIT:
                if (type == SPAWN_UNIT) {
                    object = CreateStageUnit();
                } else {
                    object = CreateCommonUnit();
                }
                if (!object)
                    break;
                object->flags = source->flags;
                object->spawnFlags |= source->spawnFlags;
                *(uint32_t *)&object->type = source->typeWord;
                object->spawn.spawnSettings = source->spawnSettings;
                *(CompactEntityPose *)&object->position = *(const CompactEntityPose *)source->position;
                break;
            case SPAWN_SMALL:
                object = CreateSmallEntity();
                if (!object)
                    break;
                object->flags = source->flags;
                object->spawnFlags |= source->spawnFlags;
                *(uint32_t *)&object->type = source->typeWord;
                object->spawn.spawnSettings = source->spawnSettings;
                *(CompactEntityPose *)&object->position = *(const CompactEntityPose *)source->position;
                break;
        }
        source++;
    }
}
