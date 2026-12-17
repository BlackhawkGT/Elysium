#include "dropship_parachute.h"
#include "state_tables.h"
#include "common_entity_dispatchers.h"
#include "entity_pool_updates.h"
#include "palette_fade.h"
#include "blade_arm_wall_flash.h"
#include "handler_tables.h"
#include "parachute_cord.h"
#include "drill_bon_bomb_tether.h"
#include "rising_puff_sprites.h"

/* 0x800EC9B8 */
DropshipParachuteAction g_dropshipParachuteStates[] = {
    DropshipParachute_Init,
    DropshipParachute_FollowParent,
};

/* 0x800ECB50 in DAT/ST49T.BIN */
ParachuteCordAction g_parachuteCordStates[] = {
    ParachuteCord_DrawEachFrame,
};
