#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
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
#include "struct_copies.h"
#include "weapon_functions.h"
#include "entity_allocators.h"
#include "glyde_tochka_targeting.h"

/* 0x800F05A0 */
uint8_t *GlydeTochka_FireArcShot(Actor *self, EntityBody *target)
{
    EntityPosition aimPoint;
    PaddedShortVector out;
    PaddedShortVector in;
    SceneObject *shell;
    Unit *flash;
    int hitPattern;
    in.x = 0;
    in.y = 0;
    in.z = -200;
    TransformPointByModelPart(self, 1, &in, &out);
    aimPoint = target->position.coordinates;
    aimPoint.y.parts.units -= 90;
    shell = CreateStageObject();
    if (shell != 0) {
        shell->flags = 1;
        shell->type = 7;
        shell->variant = 0x82;
        shell->spawnFlags |= 2;
        shell->position.components.x.parts.units = out.x;
        shell->position.components.y.parts.units = out.y;
        shell->position.components.z.parts.units = out.z;
        shell->rotation.pitch = 0;
        shell->rotation.heading = self->rotation.heading;
        shell->rotation.roll = 0;
        hitPattern = IsOffScreenAndFar(&self->position.coordinates, 0) == 0 ? 0x84ff208 : 0x1552900;
        if ((int32_t)((uint32_t)hitPattern << (NEXT_RANDOM2() & 0x1f)) >= 0) {
            aimPoint.x.parts.units += ((int)(NEXT_RANDOM2() & 0xf) - 8) * 32;
            aimPoint.z.parts.units += ((int)(NEXT_RANDOM2() & 0xf) - 8) * 32;
        } else {
            aimPoint.x.parts.units += ((int)(NEXT_RANDOM2() & 0xf) - 8) * 8;
            aimPoint.z.parts.units += ((int)(NEXT_RANDOM2() & 0xf) - 8) * 8;
        }
        shell->velocity.x = 0;
        shell->velocity.y = CalcArcSpeedY(&shell->position.coordinates, &aimPoint, 1536, 48, 6000);
        shell->velocity.z = -1536;
        shell->sizeGrowthData.blastSize = 256;
        shell->acceleration.y = 48;
        shell->moveHeading = 32;
        shell->spawn.values.spawnValue = g_entityStats[self->type]->attackDamage;
        shell->spawn.values.spawnValue2 = 0xad;
        flash = CreateCommonUnit();
        if (flash != 0) {
            flash->flags = 3;
            flash->type = 0;
            flash->variant = 3;
            flash->spawnFlags |= 2;
            flash->position.x = shell->position.components.x.parts.units;
            flash->position.y = shell->position.components.y.parts.units;
            flash->position.z = shell->position.components.z.parts.units;
            flash->spawn.values.spawnValue = 0xc0;
        }
    }
    return (uint8_t *)shell;
}
