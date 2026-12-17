#include "drache_ships.h"
#include "drill_bon.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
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
#include "servbot_mole.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "sound_names.h"
#include "entity_allocators.h"

#undef mediumDetailDistance

/* 0x800F1C2C */
void GemeinschaftGlydeCar_CalincaTundra_LobShot(Actor *self, signed char gun)
{
    struct {
        union {
            LongVector vector;
            EntityPosition coordinates;
        } target;
        short localMuzzle[4];
        short muzzle[4];
    } points;
    EntityStats *stats;
    SceneObject *shell;
    Unit *flash;
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    stats = g_entityStats[self->type];
    if ((data->statusData.status & (1 << (gun + 2))) == 0) {
        shell = CreateStageObject();
        if (shell != 0) {
            shell->flags = 1;
            shell->type = 0x24;
            shell->variant = 0;
            shell->spawnFlags |= 2;
            if (gun == 0) {
                points.localMuzzle[0] = 192;
                points.localMuzzle[1] = -184;
                points.localMuzzle[2] = 176;
                TransformPointByModelPart(self, 6, points.localMuzzle, points.muzzle);
            } else if (gun == 1) {
                points.localMuzzle[0] = 0;
                points.localMuzzle[1] = -184;
                points.localMuzzle[2] = 176;
                TransformPointByModelPart(self, 6, points.localMuzzle, points.muzzle);
            } else {
                points.localMuzzle[0] = -192;
                points.localMuzzle[1] = -184;
                points.localMuzzle[2] = 176;
                TransformPointByModelPart(self, 6, points.localMuzzle, points.muzzle);
            }
            shell->position.components.x.parts.units = points.muzzle[0];
            shell->position.components.y.parts.units = points.muzzle[1];
            shell->position.components.z.parts.units = points.muzzle[2];
            points.target.coordinates = g_playerEntity.position.coordinates;
            points.target.coordinates.x.parts.units += (NEXT_RANDOM2() & 0x7f) + (uint16_t)-63;
            points.target.coordinates.z.parts.units += (NEXT_RANDOM2() & 0x7f) + (uint16_t)-63;
            shell->rotation.pitch = 0;
            shell->rotation.heading = self->rotation.heading + data->turretHeading;
            shell->rotation.roll = 0;
            shell->velocity.x = 0;
            shell->velocity.y = CalcArcSpeedY(&shell->position.coordinates, &points.target.coordinates, 1664, 16, -1);
            shell->velocity.z = -1664;
            shell->acceleration.y = 16;
            shell->spawn.settings.spawnSetting = stats->contactDamage;
            shell->spawn.settings.spawnSetting2 = 0;
            PlaySoundAt(SOUND_GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT, &shell->position.coordinates);
        }
        flash = CreateCommonUnit();
        if (flash != 0) {
            flash->flags = 3;
            flash->type = 0;
            flash->variant = 3;
            flash->spawnFlags |= 2;
            flash->position.x = shell->position.components.x.parts.units;
            flash->position.y = shell->position.components.y.parts.units;
            flash->position.z = shell->position.components.z.parts.units;
            flash->spawn.values.spawnValue = 192;
        }
    }
}
