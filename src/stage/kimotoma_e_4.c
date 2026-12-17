#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_sphere.h"
#include "hit_spheres.h"
#include "kimotoma_e_stage.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800F87EC */
void KimotomaE_RunSpawnerKind_OpenCellWhenSteppedOnOrHit(SmallEntity *spawner)
{
    uint16_t spawnX;
    Model *model;
    int cellZ;
    int cellX;
    int playerCellX;
    int playerCellZ;
    HitSphere *hitSphere;
    uint32_t id;
    uint32_t remaining;
    uint32_t previousCount;
    Player *player = &g_player;
    playerCellX = player->position.components.x.parts.units >> 9;
    playerCellZ = player->position.components.z.parts.units >> 9;
    cellX = spawner->position.x >> 9;
    cellZ = spawner->position.z >> 9;
    if (KIMOTOMA_E_CELL_SPAWNER_DATA(spawner)->modelSpawned == 0) {
        if (playerCellX - cellX + 1U <= 2 && playerCellZ - cellZ + 1U <= 2 &&
            (model = CreateStageModel(), model != 0)) {
            model->flags = ENTITY_ACTIVE;
            model->type = 0xf;
            model->variant = 0;
            model->spawnFlags |= 2;
            spawnX = spawner->position.x;
            model->position.components.x.parts.units = spawnX;
            model->position.components.y.parts.units = 0;
            model->position.components.z.parts.units = spawner->position.z;
            model->spawn.owner = (EntityBody *)spawner;
            KIMOTOMA_E_CELL_SPAWNER_DATA(spawner)->modelSpawned = 1;
        }
    } else if (playerCellX - cellX + 1U > 2 || playerCellZ - cellZ + 1U > 2) {
        KIMOTOMA_E_CELL_SPAWNER_DATA(spawner)->modelSpawned = 0;
    }
    if (playerCellX == cellX && playerCellZ == cellZ && *(signed char *)&player->airborne == 0 &&
        player->position.components.y.parts.units > spawner->position.y - 16) {
        KimotomaE_SpawnGroundShockwaveAndOpenCell(spawner);
        RemoveSmallEntity(spawner);
        return;
    }
    remaining = g_hitSphereCount;
    hitSphere = g_hitSpheres;
    for (;;) {
        previousCount = remaining;
        remaining--;
        if (previousCount == 0)
            break;
        id = hitSphere->id;
        if ((id & HIT_CLASS_MASK) == HIT_CLASS_ENEMY ||
            ((id & HIT_CLASS_MASK) == HIT_CLASS_PLAYER_ATTACK && (hitSphere->attack & HIT_HEAVY) != 0)) {
            int hitX = hitSphere->x >> 9;
            int hitZ = hitSphere->z >> 9;
            int hitY = hitSphere->y;
            if (hitX == cellX && hitZ == cellZ && hitY + (hitSphere->shape & 0x1ff) * 4 >= spawner->position.y) {
                HitRecord *hit;
                KimotomaE_SpawnGroundShockwaveAndOpenCell(spawner);
                /* The sphere ID's low 19 bits hold the word address of its HitRecord. */
                hit = (HitRecord *)((uintptr_t)HitRecordAt(id & 0x7ffff));
                hit->flags |= HIT_BODY;
                RemoveSmallEntity(spawner);
                return;
            }
        }
        hitSphere++;
    }
}
