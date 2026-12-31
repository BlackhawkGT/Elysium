#include "blade_arm_beam.h"
#include "camera.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scene_data.h"
#include "screen_fade_tasks.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x8010A738 */
void BladeArmBeam_Init(Unit *unit)
{
    unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    ++unit->state;
}

/* 0x8010A754 */
void BladeArmBeam_DrawWhileFiring(Unit *self, void *data)
{
    Player *player = &g_player;
    if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) && player->specialWeaponFiring) {
        DrawZetsabreBeam(self, data);
        return;
    }
    RemoveUnit(self);
}

extern Handler g_bladeArmBeamStates[];

/* 0x8010A6F8 */
void UpdateBladeArmBeam(Unit *self)
{
    g_bladeArmBeamStates[self->state](self, WEAPON_UNIT_DATA(self)->trail);
}
