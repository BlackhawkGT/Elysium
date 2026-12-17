#include "world_functions.h"
#include "scalar_types.h"
#include "random.h"
#include "player_views.h"
#include "player.h"
#include "map_piece.h"
#include "geetz_wingtip_trail_work.h"
#include "game_macros.h"
#include "game_globals.h"
#include "game_functions.h"
#include "flutter_fire_model.h"
#include "flag_names.h"
#include "fixed_point.h"
#include "event_scene.h"
#include "entity.h"
#include "callbacks_entity.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800EAA18 */
void FlutterExplosionFire_Init(Model *self)
{
    Unit *spawned;
    short kind;
    short count;
    uint32_t randomValue;
    int y;
    uint32_t mapRow;
    uint32_t mapColumn;
    uint32_t mapWidth;
    short heading;
    FlutterFireData *data;
    self->flags &= ~ENTITY_VISIBLE;
    data = FLUTTER_FIRE_DATA(self);
    ZeroWordRange(data, &self->axisScale);
    data->fullStrength = 4096;
    data->strength = 4096;
    spawned = CreateStageUnit();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x12;
        spawned->subtype = 3;
    }
    count = 0;
    kind = count;
    do {
        if (kind == 3) {
            kind = 0;
        }
        spawned = CreateStageUnit();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x12;
            spawned->subtype = 4;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->variant = kind;
            spawned->position.x = self->position.components.x.parts.units;
            y = (uint16_t)self->position.components.y.parts.units + 64;
            randomValue = NEXT_RANDOM_SEED2(g_randomSeed);
            spawned->position.y = y - ((uint16_t)randomValue & 0x7f);
            spawned->position.z = self->position.components.z.parts.units;
            heading = self->rotation.heading;
            g_randomSeed = randomValue;
            spawned->spawn.settings.spawnSetting = (heading >> 4) + 64 - ((uint8_t)(randomValue >> 7) & 0x7f);
            spawned->spawn.settings.spawnSetting3 = ((uint8_t)(g_randomSeed >> 14) & 0xf) + 24;
        }
        kind++;
        count++;
    } while (count < 16);
    mapRow = (int16_t)((self->position.components.z.parts.units >> 9) + 64) - (uint32_t)g_mapCellMinZ;
    mapWidth = g_mapCellCountX;
    mapColumn = (int16_t)((self->position.components.x.parts.units >> 9) + 64) - (uint32_t)g_mapCellMinX;
    SetMapPieceState(g_mapCells[mapWidth * mapRow + mapColumn].attribute, 1);
    StartCameraShake(CAMERA_SHAKE_FORCE, 24576, 2048);
    PlaySoundAt(SOUND_LARGE_EXPLOSION, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
}
