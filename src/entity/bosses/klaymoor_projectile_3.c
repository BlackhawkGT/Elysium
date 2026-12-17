#include "game_records.h"
#include "klaymoor_projectile_state_calls.h"
#include "boss_master_tables2.h"
#include "struct_copies.h"
#include "angles.h"
#include "attached_flame_work.h"
#include "audio_listener.h"
#include "boss_functions.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "klaymoor.h"
#include "klaymoor_projectile_tables.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F208C */
void KlaymoorProjectile_Init(SceneObject *self)
{
    Actor *parent;
    KlaymoorProjectileData *data;
    int index;
    SVECTOR localPoint;
    SVECTOR point;
    KlaymoorWaveData *wave;
    data = KLAYMOOR_PROJECTILE_DATA(self);
    wave = KLAYMOOR_WAVE_DATA(self);
    parent = data->parent;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_klaymoorProjectileCollisionShape;
    self->entityCollision = 0;
    ZeroWordRange(&data->timer, &data->unusedTail[2]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    index = (signed char)self->spawn.settings.spawnSetting << 2;
    localPoint.x = g_klaymoorProjectileLaunchPoints[index++];
    localPoint.y = g_klaymoorProjectileLaunchPoints[index++];
    localPoint.z = g_klaymoorProjectileLaunchPoints[index++];
    TransformPointByModelPart(parent, g_klaymoorProjectileLaunchPoints[index], &localPoint, &point);
    self->position.components.x.parts.units = point.x;
    self->position.components.y.parts.units = point.y;
    self->position.components.z.parts.units = point.z;
    switch (self->variant) {
        case 1:
            *(EntityFacing *)&self->rotation = *(EntityFacing *)&parent->rotation;
            self->rotation.heading += 384 - (signed char)self->spawn.settings.spawnSetting * 256;
            wave->phase = 0;
            break;
        case 2:
            *(EntityFacing *)&self->rotation = *(EntityFacing *)&parent->rotation;
            for (index = 4; index >= 0; index--) {
                wave->points[index].x = self->position.components.x.parts.units;
                wave->points[index].y = self->position.components.y.parts.units;
                wave->points[index].z = self->position.components.z.parts.units;
            }
            for (index = 9; index >= 5; index--) {
                wave->points[index].x = self->position.components.x.parts.units;
                wave->points[index].y = self->position.components.y.parts.units;
                wave->points[index].z = self->position.components.z.parts.units;
            }
            wave->phase = 0;
            break;
        case 3:
            *(EntityFacing *)&self->rotation = *(EntityFacing *)&parent->rotation;
            self->position.components.y.parts.units -= 32;
            data->radius = 0;
            data->mode = 0x23;
            wave->phase = 0;
            break;
        case 4:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveObject(self);
                return;
            }
            self->flags |= ENTITY_VISIBLE;
            self->scale.x = 384;
            self->scale.y = 384;
            self->scale.z = 384;
            data->signal = FindAreaSignalForEntity(self, self->variant);
            data->waitSignal = FindAreaSignal(0x20, 0x3a, 1);
            wave->phase = 0;
            break;
        default:
            *(EntityFacing *)&self->rotation = *(EntityFacing *)&parent->rotation;
            wave->phase = 0;
            break;
    }
    ENTITY_START_STATE(self, 1);
}
