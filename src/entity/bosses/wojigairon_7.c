#include "angles.h"
#include "boss_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "struct_copies.h"
#include "wojigairon.h"
#include "wojigairon_movement.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EC138 */
void Wojigairon_SpawnShotAtPlayer(Actor *self)
{
    WojigaironData *data = (WojigaironData *)&self->data;
    const EntityStats *stats;
    SceneObject *shot;
    PaddedShortVector partPoint;
    PaddedShortVector muzzle;
    EntityPosition target;
    if (self->statsRow == 2)
        stats = g_entityStats[self->type] + (g_wojigaironShotStatsRows[self->statsRow] * 2 + 1);
    else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0)
        stats = g_entityStats[self->type] + g_wojigaironShotStatsRows[self->statsRow] * 2;
    else
        stats = g_entityStats[self->type] + (g_wojigaironShotStatsRows[self->statsRow] * 2 + 1);
    if (Wojigairon_IsTargetBehind(self, &g_playerEntity.position.coordinates, 0x80) == 0 && data->shotTimer == 0)
        return;
    if (self->animationEvents & 0x40)
        data->shotTimer = 1;
    switch (data->shotTimer) {
        case 3:
            self->parts[5].display |= PART_HIDDEN;
            break;
        case 4:
            self->parts[4].display |= PART_HIDDEN;
            break;
        case 20:
            shot = CreateStageObject();
            if (shot != 0) {
                shot->flags = 1;
                shot->type = 0xf;
                shot->spawnFlags |= 2;
                partPoint.x = 0;
                partPoint.y = 0;
                if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0 && self->statsRow != 2) {
                    partPoint.z = -256;
                } else {
                    partPoint.z = -128;
                }
                TransformPointByModelPart(self, 3, &partPoint, &muzzle);
                shot->position.components.x.parts.units = muzzle.x;
                shot->position.components.y.parts.units = muzzle.y;
                shot->position.components.z.parts.units = muzzle.z;
                *(uint32_t *)&shot->velocity = 0;
                shot->velocity.z = -1280;
                target = g_playerEntity.position.coordinates;
                target.y.parts.units -= 100;
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, &target) + ANGLE_180;
                shot->rotation.heading = self->rotation.heading + data->headTurn;
                shot->rotation.roll = 0;
                shot->spawn.spawnSettings = 0x40430;
                shot->subPhase = stats->shotDamage;
            }
            break;
        case 30:
            self->parts[4].display &= ~PART_HIDDEN;
            break;
        case 31:
            self->parts[5].display &= ~PART_HIDDEN;
            data->shotTimer = 0;
            break;
    }
    if (data->shotTimer != 0)
        data->shotTimer++;
}
