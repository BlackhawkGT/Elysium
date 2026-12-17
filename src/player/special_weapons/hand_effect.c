#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "state_tables.h"
#include "vacuum_arm_work.h"
#include "wrapped_weapon_updates.h"

/* 0x8010A3CC */
void VacuumArmVortex_FadeOut(Unit *self, ParticleSet *data)
{
    if (--*(signed char *)&self->spawn.settings.spawnSetting3) {
        Player *player = &g_player;
        self->position.x = player->partPositions[4].x;
        self->position.y = player->partPositions[4].y;
        self->position.z = player->partPositions[4].z;
        DrawVacuumArmVortex(self, data);
        return;
    }
    RemoveUnit(self);
}
