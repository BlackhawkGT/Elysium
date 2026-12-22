#include "angles.h"
#include "audio_state.h"
#include "blitzkrieg.h"
#include "blitzkrieg_calls.h"
#include "blitzkrieg_motion_tables.h"
#include "blitzkrieg_player_areas.h"
#include "blitzkrieg_scene_steps.h"
#include "blitzkrieg_spot_tables.h"
#include "blitzkrieg_states.h"
#include "blitzkrieg_target.h"
#include "blitzkrieg_work.h"
#include "bola_attack_tables.h"
#include "bola_kon.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_drache_drops.h"
#include "handler_tables.h"
#include "machine_functions.h"
#include "machines_small.h"
#include "main_video_task.h"
#include "mammoo.h"
#include "math_macros.h"
#include "menu_data.h"
#include "midosu.h"
#include "midosu_collision.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "model_state_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "render_data.h"
#include "rush_mammoo_update.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

CollisionShape g_blitzkriegVariant1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x80100D78 */
BlitzkriegAreaCenter g_blitzkriegAreaCenters[5] = {
    { -2560, 0, -2048, 0 }, { -2560, 0, 2048, 0 }, { 2560, 0, -2048, 0 }, { 2560, 0, 2048, 0 }, { 0, 0, 0, 0 },
};

extern ActorSceneFunc g_blitzkriegSceneSteps[];

extern ActorFunc g_blitzkriegSurfaceSteps[7];

CellArea g_blitzkriegPlayerAreas[4] = {
    /* 0 */ { -7, -6, 3, 3 },
    /* 1 */ { -7, 2, 3, 3 },
    /* 2 */ { 2, -6, 3, 3 },
    /* 3 */ { 2, 2, 3, 3 },
};

/* 0x80100D34 */
CollisionShape g_blitzkriegCollisionShape = { -255, 255, -512, 0, -255, 255 };

BlitzkriegCue g_blitzkriegBurrowCues[30] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 0 },      { 0, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 5, BLITZKRIEG_CUE_VELOCITY_Z, -1114 },  { 6, BLITZKRIEG_CUE_VELOCITY_Z, -3473 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -1294 },  { 9, BLITZKRIEG_CUE_VELOCITY_Y, 770 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, 417 },   { 10, BLITZKRIEG_CUE_VELOCITY_Z, -1916 },
    { 11, BLITZKRIEG_CUE_VELOCITY_Z, -212 },  { 19, BLITZKRIEG_CUE_VELOCITY_Z, -892 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, -1449 }, { 23, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 24, BLITZKRIEG_CUE_HIDE_PART, 6 },      { 24, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 4 },      { 25, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 9 },      { 25, BLITZKRIEG_CUE_HIDE_PART, 10 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 11 },     { 26, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 3 },      { 26, BLITZKRIEG_CUE_HIDE_PART, 12 },
    { 27, BLITZKRIEG_CUE_VELOCITY_Y, 0 },     { 27, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 15 },     { 28, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 5 },      { 30, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 30, BLITZKRIEG_CUE_HIDE_PART, 14 },     { 30, BLITZKRIEG_CUE_END, 0 },
};

CollisionShape g_blitzkriegSmallCollisionShape = { -128, 128, -315, -155, -128, 128 };

BlitzkriegCue g_blitzkriegLeapAndDiveCues[56] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 0 },      { 0, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 0, BLITZKRIEG_CUE_HIDE_PART, 16 },      { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 1 },       { 1, BLITZKRIEG_CUE_SHOW_PART, 3 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Y, -2244 },  { 1, BLITZKRIEG_CUE_VELOCITY_Z, -1236 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 15 },      { 3, BLITZKRIEG_CUE_VELOCITY_Z, -2252 },
    { 3, BLITZKRIEG_CUE_SHOW_PART, 2 },       { 3, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 3, BLITZKRIEG_CUE_SHOW_PART, 16 },      { 4, BLITZKRIEG_CUE_VELOCITY_Z, -1245 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },       { 4, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 6 },       { 5, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 9 },       { 6, BLITZKRIEG_CUE_VELOCITY_Y, -933 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 10 },      { 7, BLITZKRIEG_CUE_SHOW_PART, 11 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -729 },   { 8, BLITZKRIEG_CUE_SHOW_PART, 12 },
    { 9, BLITZKRIEG_CUE_SHOW_PART, 13 },      { 10, BLITZKRIEG_CUE_VELOCITY_Y, -442 },
    { 10, BLITZKRIEG_CUE_SHOW_PART, 14 },     { 12, BLITZKRIEG_CUE_VELOCITY_Y, -155 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Z, -917 },  { 15, BLITZKRIEG_CUE_VELOCITY_Y, 98 },
    { 18, BLITZKRIEG_CUE_VELOCITY_Y, 376 },   { 18, BLITZKRIEG_CUE_VELOCITY_Z, -1376 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, 507 },   { 20, BLITZKRIEG_CUE_VELOCITY_Z, -1179 },
    { 22, BLITZKRIEG_CUE_VELOCITY_Y, 925 },   { 24, BLITZKRIEG_CUE_VELOCITY_Y, 2203 },
    { 24, BLITZKRIEG_CUE_VELOCITY_Z, -1875 }, { 25, BLITZKRIEG_CUE_VELOCITY_Z, -1236 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 1 },      { 25, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 0 },      { 26, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 16 },     { 27, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 5 },      { 27, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 3 },      { 28, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 8 },      { 29, BLITZKRIEG_CUE_HIDE_PART, 9 },
    { 29, BLITZKRIEG_CUE_HIDE_PART, 10 },     { 30, BLITZKRIEG_CUE_HIDE_PART, 11 },
    { 31, BLITZKRIEG_CUE_HIDE_PART, 12 },     { 31, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 33, BLITZKRIEG_CUE_HIDE_PART, 14 },     { 33, BLITZKRIEG_CUE_END, 0 },
};

uint8_t g_blitzkriegRandomFlagTable[8] = {
    0, 0, 0, 0, 0, 1, 1, 1,
};

/* 0x80101050 */
BlitzkriegCue g_blitzkriegMissileLeapCues[57] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 1294 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, -3883 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Y, -663 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 1 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 2 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 3 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 15 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 16 },
    { 2, BLITZKRIEG_CUE_VELOCITY_Y, -1179 },
    { 2, BLITZKRIEG_CUE_VELOCITY_Z, -2932 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Y, -3629 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Z, -1941 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Z, -2711 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 6 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 9 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 10 },
    { 6, BLITZKRIEG_CUE_VELOCITY_Y, -1392 },
    { 6, BLITZKRIEG_CUE_VELOCITY_Z, -1728 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 11 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 12 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 13 },
    { 7, BLITZKRIEG_CUE_SHOW_PART, 14 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -1122 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Z, -2097 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, -745 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Y, -491 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Y, -49 },
    { 16, BLITZKRIEG_CUE_VELOCITY_Y, 229 },
    { 18, BLITZKRIEG_CUE_VELOCITY_Y, 565 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, 917 },
    { 22, BLITZKRIEG_CUE_VELOCITY_Y, 2490 },
    { 22, BLITZKRIEG_CUE_VELOCITY_Z, -3432 },
    { 23, BLITZKRIEG_CUE_VELOCITY_Y, 3530 },
    { 24, BLITZKRIEG_CUE_VELOCITY_Z, -2244 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 3 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 16 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 5 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 9 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 10 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 11 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 14 },
    { 29, BLITZKRIEG_CUE_HIDE_PART, 12 },
    { 29, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 30, BLITZKRIEG_CUE_END, 0 },
};

/* 0x80100DA0 */
CellArea g_blitzkriegArenaCells = { -8, -7, 16, 14 };

BlitzkriegDistancePicks g_blitzkriegDistancePicks = {
    { 0, 1, 0, 0, 1, 1, 0, 2 },
    { 0, 0, 0, 0, 0, 2, 0, 0 },
};

uint8_t g_blitzkriegSurfaceAttackChances[8] = { 0, 0, 0, 0, 0, 1, 1, 1 };

/* 0x80100ECC */
BlitzkriegCue g_blitzkriegLeapOntoSurfaceCues[41] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 98 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, -2490 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Z, -3784 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 1 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 16 },
    { 2, BLITZKRIEG_CUE_VELOCITY_Y, -884 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 2 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 3 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 15 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Y, -2859 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Z, -1556 },
    { 3, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Y, -1392 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Z, -1073 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 6 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 9 },
    { 6, BLITZKRIEG_CUE_VELOCITY_Y, -1122 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 10 },
    { 7, BLITZKRIEG_CUE_SHOW_PART, 11 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -933 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Z, -1531 },
    { 8, BLITZKRIEG_CUE_SHOW_PART, 12 },
    { 9, BLITZKRIEG_CUE_SHOW_PART, 13 },
    { 10, BLITZKRIEG_CUE_SHOW_PART, 14 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, -598 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Y, -303 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Y, -8 },
    { 16, BLITZKRIEG_CUE_VELOCITY_Y, 335 },
    { 18, BLITZKRIEG_CUE_VELOCITY_Y, 581 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, 1900 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, -2842 },
    { 21, BLITZKRIEG_CUE_VELOCITY_Z, -1712 },
    { 23, BLITZKRIEG_CUE_VELOCITY_Z, -843 },
    { 24, BLITZKRIEG_CUE_VELOCITY_Y, 294 },
    { 25, BLITZKRIEG_CUE_VELOCITY_Y, 8 },
    { 28, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 34, BLITZKRIEG_CUE_END, 0 },
};

BlitzkriegCue g_blitzkriegSurfaceCues[18] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, -73 },  { 0, BLITZKRIEG_CUE_VELOCITY_Z, -1785 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },     { 1, BLITZKRIEG_CUE_SHOW_PART, 15 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 16 },    { 2, BLITZKRIEG_CUE_SHOW_PART, 2 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 3 },     { 3, BLITZKRIEG_CUE_VELOCITY_Z, -892 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Z, -352 }, { 4, BLITZKRIEG_CUE_SHOW_PART, 1 },
    { 7, BLITZKRIEG_CUE_VELOCITY_Z, -172 }, { 7, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, 16 },  { 10, BLITZKRIEG_CUE_VELOCITY_Z, -90 },
    { 15, BLITZKRIEG_CUE_VELOCITY_Z, -16 }, { 20, BLITZKRIEG_CUE_VELOCITY_Y, 0 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, 0 },   { 29, BLITZKRIEG_CUE_END, 0 },
};

BlitzkriegCue g_blitzkriegSinkCues[27] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, -293 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, -40 },
    { 0, BLITZKRIEG_CUE_ACCELERATION_Y, 21 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 6 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 13, BLITZKRIEG_CUE_VELOCITY_Y, 49 },
    { 13, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 13, BLITZKRIEG_CUE_ACCELERATION_Y, 0 },
    { 16, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 17, BLITZKRIEG_CUE_VELOCITY_Y, 237 },
    { 19, BLITZKRIEG_CUE_VELOCITY_Y, 417 },
    { 20, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 20, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 22, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 22, BLITZKRIEG_CUE_HIDE_PART, 5 },
    { 24, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 25, BLITZKRIEG_CUE_VELOCITY_Y, 163 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 3 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 27, BLITZKRIEG_CUE_VELOCITY_Y, -122 },
    { 27, BLITZKRIEG_CUE_VELOCITY_Z, -180 },
    { 29, BLITZKRIEG_CUE_VELOCITY_Y, -204 },
    { 31, BLITZKRIEG_CUE_VELOCITY_Y, -131 },
    { 33, BLITZKRIEG_CUE_END, 0 },
};

BlitzkriegCue g_blitzkriegBurrowFromSurfaceCues[33] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 0 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Y, 0 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -860 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Z, -589 },
    { 9, BLITZKRIEG_CUE_VELOCITY_Y, 434 },
    { 9, BLITZKRIEG_CUE_VELOCITY_Z, -1744 },
    { 10, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 11, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 11, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 11, BLITZKRIEG_CUE_VELOCITY_Z, -1318 },
    { 12, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Z, -393 },
    { 13, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 13, BLITZKRIEG_CUE_HIDE_PART, 3 },
    { 13, BLITZKRIEG_CUE_VELOCITY_Z, -106 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Y, 262 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Z, -65 },
    { 16, BLITZKRIEG_CUE_HIDE_PART, 5 },
    { 16, BLITZKRIEG_CUE_VELOCITY_Z, -229 },
    { 17, BLITZKRIEG_CUE_VELOCITY_Z, -532 },
    { 19, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 19, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 19, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, -40 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, -1196 },
    { 21, BLITZKRIEG_CUE_HIDE_PART, 9 },
    { 23, BLITZKRIEG_CUE_HIDE_PART, 10 },
    { 24, BLITZKRIEG_CUE_HIDE_PART, 11 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 12 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 30, BLITZKRIEG_CUE_HIDE_PART, 14 },
    { 30, BLITZKRIEG_CUE_END, 0 },
};

/* 0x800F4738 */
void Blitzkrieg_SpawnMessageTrigger(uint16_t spawnValue)
{
    SmallEntity *spawned;
    spawned = CreateSmallEntity();
    if (spawned != 0) {
        spawned->subtype = 0;
        spawned->variant = 0;
        spawned->statsRow = 0;
        spawned->flags = 1;
        spawned->type = 0x1b;
        spawned->spawn.values.spawnValue = spawnValue;
        spawned->spawn.settings.spawnSetting3 = 0xc;
        spawned->extra.gameFlag = -1;
    }
}

/* 0x800F09C4 */
void Blitzkrieg_Stagger(Actor *self)
{
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_STAGGER, &self->position.coordinates);
            self->animation = 7;
            g_blitzkriegData->statusData.status |= BLITZKRIEG_CANNOT_STAGGER;
            self->phase++;
            break;
        case 1:
            if ((((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0))) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F2DA8 */
void Blitzkrieg_StepSharedLevel(Actor *self)
{
    if (g_blitzkriegData->cloaking != 0) {
        g_blitzkriegData->cloakLevel += 32;
        if (g_blitzkriegData->cloakLevel >= 240) {
            self->flags &= ~ENTITY_VISIBLE;
            g_blitzkriegData->cloakLevel = 240;
        }
    } else {
        self->flags |= ENTITY_VISIBLE;
        g_blitzkriegData->cloakLevel -= 32;
        if (g_blitzkriegData->cloakLevel <= 0) {
            g_blitzkriegData->cloakLevel = 0;
        }
    }
}

/* 0x800EFDA0 */
void Blitzkrieg_WaitThenTurn(Actor *self)
{
    int playerNear;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->phase++;
        case 1:
            g_blitzkriegData->extra.timer--;
            if (g_blitzkriegData->extra.timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
         (playerNear = Blitzkrieg_IsPlayerNearOrOffFloor(self), playerNear != 0)) &&
        (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
         (g_blitzkriegData->statusData.status & 4) != 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF700 */
void UpdateBlitzkrieg(Actor *self)
{
    g_blitzkriegData = BLITZKRIEG_ACTOR_DATA(self)->shared;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    if ((self->spawn.settings.spawnSetting4 & 1) != 0) {
        AdjustReputation(-4500);
        g_blitzkriegData->statusData.status &= ~4u;
        if ((self->spawn.settings.spawnSetting3 & 2) == 0) {
            g_blitzkriegData->tauntTimer = 300;
            self->spawn.settings.spawnSetting4 = 0;
            ENTITY_START_STATE(self, 2);
        }
    } else {
        if ((self->spawn.settings.spawnSetting4 & 4) != 0) {
            self->spawn.settings.spawnSetting4 = 0;
            Blitzkrieg_SpawnMessageTrigger(0x66);
        }
    }
    UpdateOffscreenFlag(self, 0);
    g_blitzkriegStates[self->state](self);
}

/* 0x800F341C */
void Blitzkrieg_ChooseStateFromPlayer(Actor *self)
{
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_PLAYER_OFF_FLOOR) != 0) {
        if (GetEntityFloorHeight((EntityBody *)&g_player) == -256) {
            g_blitzkriegData->playerArea = 4;
            g_blitzkriegData->motionKind = 2;
            self->animation = 15;
            self->step = 12;
            ENTITY_RESET_PHASE(self);
            return;
        }
        g_blitzkriegData->playerArea = Blitzkrieg_FindPlayerArea();
        if (g_blitzkriegData->playerArea < 4) {
            g_workPoint.parts.x = self->position.components.x.parts.units;
            g_workPoint.parts.y = 0;
            g_workPoint.parts.z = self->position.components.z.parts.units;
            if (GetDistanceXZShort(&g_workPoint.parts.x,
                                   &((short *)(void *)g_blitzkriegAreaCenters)[g_blitzkriegData->playerArea * 4]) <=
                1536)
                g_blitzkriegData->statusData.status |= BLITZKRIEG_NEAR_PLAYER_AREA_CENTER;
            else
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_NEAR_PLAYER_AREA_CENTER;
            g_blitzkriegData->motionKind = 2;
            self->animation = 15;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            return;
        }
        self->animation = 15;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        g_blitzkriegData->motionKind = 2;
    } else {
        g_blitzkriegData->motionKind = 2;
        self->animation = 15;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4094 */
int Blitzkrieg_IsPlayerNearOrOffFloor(void *self)
{
    int playerFloorHeight;
    if (g_blitzkriegData->playerDistance < 512) {
        return 1;
    }
    playerFloorHeight = GetEntityFloorHeight((EntityBody *)&g_player);
    return (uint32_t)(playerFloorHeight == -256);
}

/* 0x800F4230 */
void Blitzkrieg_ClampSpeed(Actor *self)
{
    if (self->velocity.z < self->headPitchData.speedLimit) {
        self->velocity.z -= self->headPitchData.speedLimit;
        if (self->velocity.z > self->headPitchData.speedLimit) {
            self->velocity.z = self->headPitchData.speedLimit;
            return;
        }
    } else if (self->velocity.z > self->headPitchData.speedLimit) {
        self->velocity.z += self->headPitchData.speedLimit;
        if (self->velocity.z < self->headPitchData.speedLimit) {
            self->velocity.z = self->headPitchData.speedLimit;
        }
    }
}

/* 0x800EFD70 */
void Blitzkrieg_MarkDefeated(Actor *self)
{
    SetGameFlag(FLAG_BLITZKRIEG_DEFEATED);
    RemoveActor(self);
}

/* 0x800F4640 */
int Blitzkrieg_MoveTowardTargetPoint(Actor *self)
{
    short position[2];
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.z.parts.units;
    TurnEntityToward((struct EntityBody *)self, (unsigned)GetAngleTo2D(&g_blitzkriegData->targetX, position),
                     self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    return Blitzkrieg_SnapToTargetPoint(self);
}

/* 0x800F4184 */
void Blitzkrieg_SpawnShockwave(Actor *self, int variant, short *relativePosition)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x5d;
        model->subtype = 0;
        model->variant = variant;
        model->statsRow = 0;
        if (relativePosition != 0) {
            model->position.components.x.value = self->position.components.x.value + (relativePosition[0] << 16);
            model->position.components.y.value = 0;
            model->position.components.z.value = self->position.components.z.value + (relativePosition[2] << 16);
        } else {
            model->position.components.x.value = self->position.components.x.value;
            model->position.components.y.value = 0;
            model->position.components.z.value = self->position.components.z.value;
        }
    }
}

/* 0x800EF82C */
void Blitzkrieg_Init(Actor *self)
{
    short life;
    int attached;
    BlitzkriegData *data;
    Model *spawnedModel;
    SmallEntity *spawnedSmallEntity;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = 0;
    self->animation = 0;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life << 4;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 48;
    self->collisionShape = &g_blitzkriegCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    data = &((BlitzkriegPartGroup *)GetModelPartGroup(self, 4))->data;
    BLITZKRIEG_ACTOR_DATA(self)->shared = data;
    g_blitzkriegData = data;
    ZeroWordRange(data, &data->unusedTail[19]);
    g_blitzkriegData->statusData.status = 4;
    g_blitzkriegData->extra.timer = 60;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ShowTopLifeGauge((struct EntityBody *)self, 0, 4, 0xffffff);
    spawnedSmallEntity = CreateSmallEntity();
    if (spawnedSmallEntity != 0) {
        spawnedSmallEntity->flags = 1;
        spawnedSmallEntity->type = 0x27;
        spawnedSmallEntity->subtype = 0;
        spawnedSmallEntity->variant = 0;
        spawnedSmallEntity->statsRow = 0;
        spawnedSmallEntity->spawnFlags = 8;
    }
    spawnedModel = CreateStageModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->type = 0x50;
        spawnedModel->subtype = 0;
        spawnedModel->variant = 0;
        spawnedModel->statsRow = 0;
        spawnedModel->spawnFlags = 10;
        spawnedModel->spawn.owner = (EntityBody *)self;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800EF9B8 */
void Blitzkrieg_RunSurfaceSteps(Actor *self)
{
    int result;
    int damage;
    uint32_t status;
    int distanceXZ;
    uint32_t heading;
    distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    g_blitzkriegData->playerDistance = distanceXZ;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    g_blitzkriegData->headingToPlayer = (short)heading;
    result = GetEntityFloorHeight((EntityBody *)&g_player);
    if (result < 0)
        g_blitzkriegData->statusData.status |= BLITZKRIEG_PLAYER_OFF_FLOOR;
    else
        g_blitzkriegData->statusData.status &= ~BLITZKRIEG_PLAYER_OFF_FLOOR;
    damage = Blitzkrieg_TakeDamage(self);
    if (damage == -1) {
        g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT_SHAPES_OFF | BLITZKRIEG_DEFEATED;
        self->spawn.settings.spawnSetting3 = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    } else {
        status = g_blitzkriegData->statusData.status;
        if ((status & BLITZKRIEG_STAGGER_HIT) != 0) {
            g_blitzkriegData->statusData.status = status | BLITZKRIEG_HIT;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else if (damage == 1) {
            g_blitzkriegData->statusData.status = status | BLITZKRIEG_HIT;
        }
    }
    g_blitzkriegSurfaceSteps[self->step](self);
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT_SHAPES_OFF) == 0) {
        AddBlitzkriegHitShapes(self, g_blitzkriegData->motionKind);
    } else {
        g_blitzkriegData->mainHit.flags = 0;
        g_blitzkriegData->chainHits[0].flags = 0;
        g_blitzkriegData->chainHits[1].flags = 0;
        g_blitzkriegData->chainHits[2].flags = 0;
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800F35A8 */
char Blitzkrieg_FindPlayerArea(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (IsInCellArea(&g_player.position.coordinates, &g_blitzkriegPlayerAreas[i]) != 0) {
            break;
        }
    }
    return (char)i;
}

/* 0x800F40E4 */
void Blitzkrieg_SpawnSmokePuffType7(const void *unusedArg, uint32_t *position)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0;
        unit->spawnFlags |= 5;
        unit->variant = 7;
        UNIT_SPATIAL_DATA(unit)->motion.position = *(const ResidualVector *)position;
        unit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 96;
    }
}

/* 0x800EFB84 */
void Blitzkrieg_RunBurrowSteps(Actor *self)
{
    int damage;
    EntityPosition *playerPosition = &g_player.position.coordinates;
    g_blitzkriegData->playerDistance = (int)(GetDistanceXZ(&self->position.coordinates, playerPosition));
    g_blitzkriegData->headingToPlayer = (short)(GetHeadingTo(playerPosition, &self->position.coordinates));
    if (GetEntityFloorHeight(&g_player) < 0)
        g_blitzkriegData->statusData.status |= BLITZKRIEG_PLAYER_OFF_FLOOR;
    else
        g_blitzkriegData->statusData.status &= ~BLITZKRIEG_PLAYER_OFF_FLOOR;
    damage = Blitzkrieg_TakeDamage(self);
    if (damage == -1) {
        self->spawn.settings.spawnSetting3 = 2;
        g_blitzkriegData->statusData.status |= BLITZKRIEG_DEFEATED;
    } else if (damage != 0) {
        g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT;
    }
    g_blitzkriegBurrowSteps[self->step](self);
    if ((g_blitzkriegData->statusData.status & (BLITZKRIEG_HIT_SHAPES_OFF | BLITZKRIEG_DEFEATED)) == 0) {
        AddBlitzkriegHitShapes((struct Actor *)self, (uint32_t)g_blitzkriegData->motionKind);
    } else {
        g_blitzkriegData->mainHit.flags = 0;
        g_blitzkriegData->chainHits[0].flags = 0;
        g_blitzkriegData->chainHits[1].flags = 0;
        g_blitzkriegData->chainHits[2].flags = 0;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_TAUNT_SHOWN) == 0) {
        g_blitzkriegData->tauntTimer--;
        if (g_blitzkriegData->tauntTimer == 0) {
            g_blitzkriegData->statusData.status |= BLITZKRIEG_TAUNT_SHOWN;
            Blitzkrieg_SpawnMessageTrigger(0x68);
        }
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800F0064 */
void Blitzkrieg_LaunchTwoMissiles(Actor *self)
{
    int i;
    int playerNear;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_TWO_MISSILES_START, &self->position.coordinates);
            g_blitzkriegData->statusData.status |= BLITZKRIEG_CANNOT_STAGGER;
            self->animation = 1;
            self->phase++;
            for (i = 0; i < 2; i++) {
                g_blitzkriegData->heldObjects[i] = CreateStageObject();
                if (g_blitzkriegData->heldObjects[i] != 0) {
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->flags = 1;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->type = 0x1f;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->subtype = 1;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->variant = 0;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->statsRow = 0;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->spawnFlags = 10;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->spawn.settings.spawnSetting =
                        g_entityStats[self->type][self->statsRow].attackDamage;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->spawn.settings.spawnSetting2 = i;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->data.blitzkriegMissile.hitData.parent = self;
                }
            }
            return;
        case 1:
            if (self->animationFrame == 50) {
                PlaySoundAt(SOUND_BLITZKRIEG_MISSILE_RELEASE, &self->position.coordinates);
                ((SceneObject *)g_blitzkriegData->heldObjects[0])->spawn.settings.spawnSetting3 = 1;
                g_blitzkriegData->heldObjects[0] = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (self->animationFrame == 65) {
                PlaySoundAt(SOUND_BLITZKRIEG_MISSILE_RELEASE, &self->position.coordinates);
                ((SceneObject *)g_blitzkriegData->heldObjects[1])->spawn.settings.spawnSetting3 = 1;
                g_blitzkriegData->heldObjects[1] = 0;
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_CANNOT_STAGGER;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                uint32_t seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
                 (playerNear = Blitzkrieg_IsPlayerNearOrOffFloor(self), playerNear != 0)) &&
                (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
                 (g_blitzkriegData->statusData.status & 4) != 0)) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F0DFC */
void Blitzkrieg_BurrowIntoGround(Actor *self)
{
    signed char frame;
    EntityPosition soundPosition;
    switch (self->phase) {
        case 0:
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->animation = 0xe;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            frame = self->animationFrame;
            if (frame == 15) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 256);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                soundPosition.x.value =
                    g_player.position.components.x.value + (uint32_t)(g_workPoint.parts.x * 0x10000);
                soundPosition.y.value = g_player.position.components.y.value;
                soundPosition.z.value =
                    g_player.position.components.z.value + (uint32_t)((uint16_t)g_workPoint.parts.z * 0x10000u);
                PlaySoundAt(SOUND_BLITZKRIEG_SLAM, &soundPosition);
            } else if (frame == 22) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 160);
                Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            } else if (frame == 29) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 140);
                Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->collisionShape = &g_blitzkriegSmallCollisionShape;
                self->position.components.y.value = (GetEntityFloorHeight(self) + 155) << 16;
                self->animation = 0xf;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -4898);
                g_blitzkriegData->motionKind = 2;
                self->velocity.z = 0;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            }
            break;
    }
}

/* 0x800F0A64 */
void Blitzkrieg_CollapseAndFadeOut(Actor *self)
{
    Model *puff;
    switch (self->phase) {
        case 0:
            self->animation = 0xb;
            PlaySoundAt(SOUND_BLITZKRIEG_DEFEAT, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xc;
                self->phase++;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                g_blitzkriegData->extra.timer = 30;
                self->phase++;
            }
            break;
        case 3:
            g_blitzkriegData->extra.timer--;
            if (g_blitzkriegData->extra.timer == 0) {
                StartScreenFade(0x1a, 0);
                self->phase++;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                ENTITY_START_STATE(self, 3);
            }
            break;
    }
    if ((++self->spawn.settings.spawnSetting2 & 3) == 0) {
        puff = CreateCommonModel();
        if (puff != 0) {
            puff->flags = 1;
            puff->type = 7;
            puff->subtype = 0;
            puff->variant = 0;
            puff->statsRow = 0;
            NEXT_RANDOM2();
            puff->position.components.x.value =
                self->position.components.x.value + ((256 - (g_randomSeed & 0x1ff)) << 16);
            puff->position.components.y.value = self->position.components.y.value - ((g_randomSeed >> 9 & 0xff) << 16);
            puff->position.components.z.value =
                self->position.components.z.value + ((256 - (g_randomSeed >> 17 & 0x1ff)) << 16);
            puff->spawn.values.spawnValue = 256;
        }
    }
}

/* 0x800F360C */
void Blitzkrieg_ApplyMotionCues(Actor *self, BlitzkriegCue *cues)
{
    BlitzkriegCue *cue;
    uint8_t action;
    cue = cues + g_blitzkriegData->cueIndex;
    if (cue->time == g_blitzkriegData->cueTime) {
        do {
            action = cue->action;
            switch (action) {
                case BLITZKRIEG_CUE_VELOCITY_Y:
                    self->velocity.y = cue->value;
                    break;
                case BLITZKRIEG_CUE_VELOCITY_Z:
                    self->velocity.z = cue->value;
                    break;
                case BLITZKRIEG_CUE_ACCELERATION_Y:
                    self->acceleration.y = cue->value;
                    break;
                case BLITZKRIEG_CUE_SHOW_PART:
                    self->parts[cue->value].display &= ~PART_HIDDEN;
                    break;
                case BLITZKRIEG_CUE_HIDE_PART:
                    self->parts[cue->value].display |= PART_HIDDEN;
                    break;
                case BLITZKRIEG_CUE_END:
                default:
                    return;
            }
            cue++;
            g_blitzkriegData->cueIndex++;
        } while (cue->time == g_blitzkriegData->cueTime);
    }
    g_blitzkriegData->cueTime++;
}

/* 0x800F2114 */
void Blitzkrieg_LeapAndDive(Actor *self)
{
    EntityPosition *position;
    uint8_t currentPhase;
    EntityPosition soundPosition;

    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_LEAP_AND_DIVE_START, &self->position.coordinates);
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            currentPhase = self->phase;
            self->flags |= ENTITY_VISIBLE;
            self->turnSpeed = 128;
            self->animation = 17;
            self->position.components.y.value = 0x1d00000;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase = currentPhase + 1;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapAndDiveCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Blitzkrieg_SpawnShockwave(self, 1, 0);
            PlaySoundAt(SOUND_BLITZKRIEG_SHOCKWAVE, &self->position.coordinates);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapAndDiveCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->parts[16].display &= ~PART_HIDDEN;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
                self->flags &= ~ENTITY_VISIBLE;
            }
            if (self->animationFrame == 24) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 130);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                position = &self->position.coordinates;
                StartCameraShakeAt(8192, 768, 256, 7168, position);
                StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, position);
                soundPosition.x.value = position->x.value + (uint32_t)(int32_t)g_workPoint.parts.x * 0x10000;
                soundPosition.y.value = self->position.components.y.value;
                soundPosition.z.value =
                    self->position.components.z.value + (uint32_t)(uint16_t)g_workPoint.parts.z * 0x10000;
                PlaySoundAt(SOUND_BLITZKRIEG_SLAM, &soundPosition);
                return;
            }
            break;
    }
}

/* 0x800F3E54 */
void Blitzkrieg_ThrowAtPlayer(Actor *self)
{
    Model *thrown;
    EntityPosition target;
    PlaySoundAt(SOUND_BLITZKRIEG_THROW, &self->position.coordinates);
    thrown = CreateStageModel();
    if (thrown != 0) {
        thrown->flags = 1;
        thrown->type = 0x53;
        thrown->subtype = 0;
        thrown->variant = (uint8_t)(NEXT_RANDOM2() % 6);
        thrown->statsRow = 0;
        thrown->spawnFlags |= 2;
        thrown->spawn.settings.spawnSetting = g_entityStats[self->type][self->statsRow].shotDamage;
        thrown->position.components.x.value = self->position.components.x.value;
        thrown->position.components.y.value = self->position.components.y.value - 0x1000000;
        thrown->position.components.z.value = self->position.components.z.value;
        if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
            NEXT_RANDOM2();
            target.x.value = g_playerEntity.position.components.x.value + ((g_randomSeed & 0x1ff) - 256) * 0x10000;
            target.y.value = g_playerEntity.position.components.y.value + ((g_randomSeed >> 9 & 0x1ff) - 384) * 0x10000;
            target.z.value =
                g_playerEntity.position.components.z.value + ((g_randomSeed >> 18 & 0x1ff) - 256) * 0x10000;
        } else {
            NEXT_RANDOM2();
            target.x.value = g_playerEntity.position.components.x.value + ((g_randomSeed & 0x7f) - 64) * 0x10000;
            target.y.value = g_playerEntity.position.components.y.value + ((g_randomSeed >> 7 & 0x7f) - 192) * 0x10000;
            target.z.value = g_playerEntity.position.components.z.value + ((g_randomSeed >> 14 & 0x7f) - 64) * 0x10000;
        }
        thrown->velocity.y = CalcArcSpeedY(&thrown->position.coordinates, &target, 1040, 20, -1);
        thrown->velocity.z = -1040;
        thrown->acceleration.y = 20;
        thrown->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
    }
}

/* 0x800F31C8 */
void Blitzkrieg_SetupSharedMotion(Actor *self, uint32_t direction)
{
    uint32_t seed;
    g_blitzkriegData->spotDistance = 2;
    switch (direction) {
        case 0:
            if (self->position.components.x.value < 0) {
                g_blitzkriegData->targetZ = -(g_blitzkriegSideDistance >> 5);
                g_blitzkriegData->moveHeading = 2048;
            } else {
                g_blitzkriegData->targetZ = g_blitzkriegSideDistance >> 5;
                g_blitzkriegData->moveHeading = 0;
            }
            seed = NEXT_RANDOM2();
            g_blitzkriegData->targetX = (seed & 0x7ff) - 1024;
            break;
        case 1:
            g_blitzkriegData->targetZ = g_blitzkriegSideDistance >> 5;
            g_blitzkriegData->moveHeading = 0;
            seed = NEXT_RANDOM2();
            g_blitzkriegData->targetX = (seed & 0x7ff) - 1024;
            break;
        case 2:
            g_blitzkriegData->targetZ = -(g_blitzkriegSideDistance >> 5);
            g_blitzkriegData->moveHeading = 2048;
            seed = NEXT_RANDOM2();
            g_blitzkriegData->targetX = (seed & 0x7ff) - 1024;
            break;
        case 3:
            seed = NEXT_RANDOM2();
            if (g_randomSeed & 1) {
                g_blitzkriegData->targetZ = -(g_blitzkriegSideDistance >> 5);
                g_blitzkriegData->moveHeading = 2048;
            } else {
                g_blitzkriegData->targetZ = g_blitzkriegSideDistance >> 5;
                g_blitzkriegData->moveHeading = 0;
            }
            g_blitzkriegData->targetX = ((g_randomSeed >> 1) & 0x7ff) - 1024;
        default:
            break;
    }
    seed = NEXT_RANDOM2();
    if (g_blitzkriegRandomFlagTable[seed & 7] == 0) {
        g_blitzkriegData->statusData.status &= ~BLITZKRIEG_SURFACE_AT_SPOT;
    } else {
        g_blitzkriegData->statusData.status |= BLITZKRIEG_SURFACE_AT_SPOT;
    }
}

/* 0x800F235C */
void Blitzkrieg_LeapAndFireMissile(Actor *self)
{
    EntityPosition soundPosition;
    ResidualVector startOffset;
    ResidualVector shockwaveOffset;
    PartPosition *partPosition;
    SceneObject *object;

    switch (self->phase) {
        case 0: {
            EntityPosition *position;
            position = &self->position.coordinates;
            PlaySoundAt(SOUND_BLITZKRIEG_LEAP_AND_MISSILE_START, position);
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->flags |= ENTITY_VISIBLE;
            self->turnSpeed = 128;
            self->animation = 0x12;
            self->position.components.y.value = WORLD_UNITS(155);
            startOffset = MakeHeadingVectorXZ(self->rotation.heading, -4898);
            g_workPoint.parts = startOffset;
            self->position.components.x.value += g_workPoint.parts.x << 12;
            self->position.components.z.value += g_workPoint.parts.z << 12;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegMissileLeapCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Blitzkrieg_SpawnShockwave(self, 1, 0);
            PlaySoundAt(SOUND_BLITZKRIEG_SHOCKWAVE, position);
            break;
        }
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegMissileLeapCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->parts[16].display &= ~PART_HIDDEN;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
                self->flags &= ~ENTITY_VISIBLE;
            }
            if (self->animationFrame == 25) {
                EntityPosition *position;
                shockwaveOffset = MakeHeadingVectorXZ(self->rotation.heading, 130);
                g_workPoint.parts = shockwaveOffset;
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                position = &self->position.coordinates;
                StartCameraShakeAt(8192, 768, 256, 7168, position);
                StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, position);
                /* The sound plays at the body, so this position is never used. */
                soundPosition.x.value = self->position.components.x.value + (uint32_t)(g_workPoint.parts.x * 0x10000);
                soundPosition.y.value = self->position.components.y.value;
                soundPosition.z.value =
                    self->position.components.z.value + (uint32_t)((uint16_t)g_workPoint.parts.z * 0x10000u);
                PlaySoundAt(SOUND_BLITZKRIEG_SLAM, position);
            }
            if (self->animationFrame == 28) {
                partPosition = GetModelPartPosition(self, 0xe);
                object = CreateStageObject();
                if (object != 0) {
                    object->flags = 1;
                    object->type = 0x1f;
                    object->subtype = 0;
                    object->variant = 0;
                    object->statsRow = 0;
                    object->spawnFlags |= 2;
                    object->position.components.x.value = partPosition->x << 16;
                    object->position.components.y.value = partPosition->y << 16;
                    object->position.components.z.value = partPosition->z << 16;
                    object->spawn.settings.spawnSetting = g_entityStats[self->type][self->statsRow].stunDamage;
                    object->spawn.settings.spawnSetting2 =
                        g_entityStats[self->type][self->statsRow].typeValues.blitzkrieg.missileExplosionDamage;
                    PlaySoundAt(SOUND_BLITZKRIEG_MISSILE_LAUNCH, &object->position.coordinates);
                }
            }
            break;
    }
}

/* ABS evaluates its argument twice, so the turn call runs twice. */
/* 0x800EFEA4 */
void Blitzkrieg_TurnTowardPlayer(Actor *self)
{
    uint8_t currentPhase;
    int playerNear;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_TURN_START, &self->position.coordinates);
            self->animation = 0;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->phase++;
        case 1:
            if (ABS(TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed)) <=
                self->turnSpeed) {
                self->phase++;
            }
            break;
        case 2:
            self->rotation.heading = g_blitzkriegData->headingToPlayer;
            if (g_blitzkriegData->playerDistance >= 3584) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            } else {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
         (playerNear = Blitzkrieg_IsPlayerNearOrOffFloor(self), playerNear != 0)) &&
        (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
         (g_blitzkriegData->statusData.status & 4) != 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F2B28 */
void Blitzkrieg_ExplodeAndFadeToWhite(Actor *self)
{
    Model *model;
    SmallEntity *smallEntity;
    int32_t xOffset;
    int32_t zOffset;
    switch (self->phase) {
        case 0:
            self->flags &= ~ENTITY_VISIBLE;
            PlaySoundAt(SOUND_BLITZKRIEG_DEFEAT, &self->position.coordinates);
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->flags = 1;
                smallEntity->type = 0x18;
                smallEntity->subtype = 0;
                smallEntity->variant = 0x7c;
                smallEntity->statsRow = 0;
                smallEntity->spawn.values.spawnValue = 0x7fff;
            }
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 7;
                model->subtype = 0;
                model->variant = 0;
                model->statsRow = 0;
                model->position.components.x.value = self->position.components.x.value;
                model->position.components.y.value = 0;
                model->position.components.z.value = self->position.components.z.value;
                model->spawn.values.spawnValue = 256;
            }
            Blitzkrieg_SpawnShockwave(self, 2, 0);
            g_blitzkriegData->extra.timer = 60;
            self->phase++;
            break;
        case 1:
            g_blitzkriegData->extra.timer--;
            if (g_blitzkriegData->extra.timer == 0) {
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                self->phase++;
            }
            if ((g_blitzkriegData->extra.timer & 7) == 0) {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->subtype = 0;
                    model->variant = 0;
                    model->statsRow = 0;
                    NEXT_RANDOM2();
                    xOffset = (g_randomSeed & 0xff) - 128;
                    model->position.components.x.value = self->position.components.x.value - xOffset;
                    model->position.components.y.value = 0;
                    zOffset = (int32_t)((g_randomSeed >> 8) & 0xffu) - 128;
                    model->position.components.z.value =
                        (int32_t)((uint32_t)self->position.components.z.value - (uint32_t)zOffset);
                    model->spawn.values.spawnValue = 256;
                }
                g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed >> 16 & 0xfff, 128);
                Blitzkrieg_SpawnShockwave(self, 2, &g_workPoint.point.x);
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
    }
}

/* 0x800F3748 */
uint32_t Blitzkrieg_TakeDamage(Actor *self)
{
    int damage;
    uint32_t allHits;
    int i;
    BlitzkriegData *data = g_blitzkriegData;
    damage = data->mainHit.flags & HIT_DAMAGE;
    data->statusData.status &= ~BLITZKRIEG_STAGGER_HIT;
    allHits = data->mainHit.flags | data->chainHits[0].flags | data->chainHits[1].flags | data->chainHits[2].flags;
    for (i = 0; i < 3; i++) {
        if ((uint32_t)damage < (data->chainHits[i].flags & HIT_DAMAGE)) {
            damage = data->chainHits[i].flags & HIT_DAMAGE;
        }
    }
    if ((allHits & 0x1d0000) != 0 && damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((g_blitzkriegData->statusData.status & BLITZKRIEG_INVULNERABLE) == 0) {
            if (AddEntityLife(self, -damage) != 0) {
                return -1;
            }
            if (damage >= (g_entityStats[self->type] + self->statsRow)->typeValues.blitzkrieg.staggerDamage * 2) {
                if ((g_blitzkriegData->statusData.status & BLITZKRIEG_CANNOT_STAGGER) == 0) {
                    g_blitzkriegData->statusData.status |= BLITZKRIEG_STAGGER_HIT;
                }
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800F5598 */
void ServbotMole_ShakeAndTurnToPlayer(Actor *self)
{
    int d;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 48;
            g_servbotMoleData->timer = 20;
            self->subPhase = 0;
            self->phase++;
        case 1:
            self->position.components.y.value = GetEntityFloorHeight(self) << 16;
            if (++self->subPhase & 1)
                self->position.components.y.value += 0x40000;
            d = ABS(TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    self->turnSpeed);
            if (g_servbotMoleData->timer != 0)
                g_servbotMoleData->timer--;
            if (d <= self->turnSpeed && g_servbotMoleData->timer == 0) {
                self->position.components.y.value = GetEntityFloorHeight(self) << 16;
                if (GetEntityFloorHeight((EntityBody *)&g_player) < 0) {
                    self->step = 7;
                } else {
                    self->step = 6;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* ABS evaluates its argument twice, so the turn call runs twice. */
/* 0x800F0C34 */
void Blitzkrieg_StartBurrowFight(Actor *self)
{
    switch (self->phase) {
        case 0:
            g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT_SHAPES_OFF;
            self->phase++;
            Blitzkrieg_SpawnMessageTrigger(0x65);
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (0 > g_playerPosZ.parts.units) {
                    g_blitzkriegData->moveHeading = 2048;
                } else {
                    g_blitzkriegData->moveHeading = 0;
                }
                self->animation = 0xd;
                self->phase += 2;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xd;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (ABS(TurnEntityToward((struct EntityBody *)self, (uint16_t)g_blitzkriegData->moveHeading,
                                         self->turnSpeed)) < self->turnSpeed) {
                    g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT_SHAPES_OFF;
                    g_blitzkriegData->motionKind = 0;
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
}

/* 0x800F068C */
void Blitzkrieg_Guard(Actor *self)
{
    uint32_t seed;
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            PlaySoundAt(SOUND_BLITZKRIEG_GUARD_START, &self->position.coordinates);
            self->spawn.settings.spawnSetting3 |= 1;
            g_blitzkriegData->motionKind = 1;
            g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT_SHAPES_OFF;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_CANNOT_STAGGER;
            self->animation = 8;
            self->phase++;
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
                self->phase++;
                return;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed);
            if (g_blitzkriegData->soundTimer != 0) {
                g_blitzkriegData->soundTimer--;
            }
            if ((self->spawn.settings.spawnSetting4 & 2) != 0) {
                if (g_blitzkriegData->soundTimer == 0) {
                    seed = NEXT_RANDOM2();
                    if ((seed & 1) != 0) {
                        PlaySoundAt(0x2fd, &self->position.coordinates);
                    } else {
                        PlaySoundAt(0x2fe, &self->position.coordinates);
                    }
                    seed = NEXT_RANDOM2();
                    g_blitzkriegData->soundTimer = (seed & 0x1f) + 60;
                }
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
            } else if (Blitzkrieg_IsPlayerNearOrOffFloor(self) != 0) {
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
            }
            if (--g_blitzkriegData->extra.timer == 0 || (g_blitzkriegData->statusData.status & 4) == 0) {
                self->spawn.settings.spawnSetting3 &= 0xfe;
                self->animation = 10;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((self->animationStatus & 8) != 0) {
                self->spawn.settings.spawnSetting3 &= 0xfe;
                g_blitzkriegData->motionKind = 0;
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT_SHAPES_OFF;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F46B0 */
int Blitzkrieg_SnapToTargetPoint(Actor *self)
{
    int speed;
    if (self->velocity.z < 0) {
        speed = -self->velocity.z;
    } else {
        speed = self->velocity.z;
    }
    if ((uint32_t)((self->position.components.x.value >> 12) - g_blitzkriegData->targetX * 16 + speed) <
            (uint32_t)(speed * 2) &&
        (uint32_t)((self->position.components.z.value >> 12) - g_blitzkriegData->targetZ * 16 + speed) <
            (uint32_t)(speed * 2)) {
        self->position.components.x.value = g_blitzkriegData->targetX << 16;
        self->position.components.z.value = g_blitzkriegData->targetZ << 16;
        return 1;
    }
    return 0;
}

/* 0x800F2E48 */
void Blitzkrieg_ChooseNextMove(Actor *self)
{
    EntityPosition landingSpot;
    EntityPosition playerSpot;
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_PICKING_RANDOM_SPOTS) == 0) {
        if (g_blitzkriegSurfaceAttackChances[(g_randomSeed = NEXT_RANDOM_SEED2(g_randomSeed)) & 7] != 0 &&
            TestLineMapCollision(&self->position.coordinates, &self->previousPosition,
                                 &g_blitzkriegLandingCollisionShape, 2) == 0 &&
            IsInCellArea(&self->position.coordinates, &g_blitzkriegArenaCells) == 1) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
    }
    g_blitzkriegData->spotDistance = g_blitzkriegDistancePicks.landing[NEXT_RANDOM2() & 7];
    if (g_blitzkriegData->statusData.status & BLITZKRIEG_PICKING_RANDOM_SPOTS) {
        g_blitzkriegData->moveHeading = NEXT_RANDOM2() & 0xfff;
        g_workVector = BuildScaledAngleVector(g_blitzkriegData->moveHeading,
                                              g_blitzkriegSpotDistances[g_blitzkriegData->spotDistance]);
        g_blitzkriegData->randomSpotTries++;
    } else {
        g_blitzkriegData->moveHeading = GetHeadingTo(&self->position.coordinates, &g_player.position.coordinates);
        g_workVector = BuildScaledAngleVector(g_blitzkriegData->moveHeading,
                                              g_blitzkriegSpotDistances[g_blitzkriegData->spotDistance]);
    }
    landingSpot.x.value = g_player.position.components.x.value + g_workVector.x;
    landingSpot.y.value = WORLD_UNITS(155);
    landingSpot.z.value = g_player.position.components.z.value + g_workVector.z;
    playerSpot.x.value = g_player.position.components.x.value;
    playerSpot.y.value = WORLD_UNITS(155);
    playerSpot.z.value = g_player.position.components.z.value;
    if (TestLineMapCollision(&landingSpot, &landingSpot, &g_blitzkriegLandingCollisionShape, 2) == 0 &&
        IsInCellArea(&landingSpot, &g_blitzkriegArenaCells) == 1 &&
        TestLineMapCollision(&playerSpot, &playerSpot, &g_blitzkriegLandingCollisionShape, 2) == 0 &&
        IsInCellArea(&playerSpot, &g_blitzkriegArenaCells) == 1) {
        g_blitzkriegData->targetX = landingSpot.x.parts.units;
        g_blitzkriegData->targetZ = landingSpot.z.parts.units;
        g_blitzkriegData->moveHeading += 2048;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    } else if (g_blitzkriegData->randomSpotTries >= 12) {
        Blitzkrieg_SetupSharedMotion(self, 0);
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    g_blitzkriegData->statusData.status |= BLITZKRIEG_PICKING_RANDOM_SPOTS;
}

/* 0x800F1EA0 */
void Blitzkrieg_LeapOntoSurface(Actor *self)
{
    EntityPosition soundSpot;

    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_LEAP_ONTO_SURFACE_START, &self->position.coordinates);
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->flags |= ENTITY_VISIBLE;
            self->turnSpeed = 128;
            self->animation = 16;
            self->position.components.y.value = WORLD_UNITS(155);
            g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, -4898);
            self->position.components.x.value += g_workPoint.parts.x * 4096;
            self->position.components.z.value += g_workPoint.parts.z * 4096;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapOntoSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Blitzkrieg_SpawnShockwave(self, 1, 0);
            PlaySoundAt(SOUND_BLITZKRIEG_SHOCKWAVE, &self->position.coordinates);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapOntoSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            if (self->animationFrame == 21) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 130);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                StartCameraShakeAt(8192, 768, 256, 7168, &self->position.coordinates);
                StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, &self->position.coordinates);
                soundSpot.x.value = self->position.components.x.value + g_workPoint.parts.x * 0x10000;
                soundSpot.y.value = self->position.components.y.value;
                soundSpot.z.value = self->position.components.z.value + g_workPoint.parts.z * 0x10000;
                PlaySoundAt(SOUND_BLITZKRIEG_LAND, &soundSpot);
            }
            break;
    }
}

/* 0x800F1244 */
void Blitzkrieg_SurfaceAndAttack(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->flags |= ENTITY_VISIBLE;
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->rotation.heading = g_blitzkriegData->headingToPlayer;
            self->turnSpeed = 64;
            self->animation = 0x13;
            self->phase++;
            self->position.components.y.value = WORLD_UNITS(155);
            g_workVector = BuildScaledAngleVector(self->rotation.heading, -4898);
            self->position.components.x.value += g_workVector.x;
            self->position.components.z.value += g_workVector.z;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 256);
            Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                PlaySoundAt(0x2fa, &self->position.coordinates);
                g_blitzkriegData->extra.timer = 3;
                self->animation = 0x14;
                self->phase++;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (--g_blitzkriegData->extra.timer == 0) {
                    g_blitzkriegData->cueIndex = 0;
                    g_blitzkriegData->cueTime = 0;
                    self->position.components.y.value = BLITZKRIEG_END_CUE_HEIGHT;
                    Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSinkCues);
                    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                    self->velocity.y += self->acceleration.y;
                    self->animation = 0x15;
                    self->phase++;
                } else {
                    self->previousAnimation = 0xff;
                }
            }
            break;
        case 3:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSinkCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xf;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            }
            if (self->animationFrame == 8) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 256);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
            }
            break;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_DEFEATED) != 0) {
        self->step = 13;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F27E0 */
void Blitzkrieg_BurrowFromSurface(Actor *self)
{
    signed char frame;
    switch (self->phase) {
        case 0:
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->animation = 0xe;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowFromSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowFromSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            frame = self->animationFrame;
            if (frame == 7) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 128);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
            } else if (frame == 14 || frame == 21) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 128);
                Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xf;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -4898);
                g_blitzkriegData->motionKind = 2;
                self->velocity.z = 0;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            }
            break;
    }
}

/* 0x800F26EC */
void Blitzkrieg_TurnTowardPlayerOnSurface(Actor *self)
{
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 64;
            self->position.components.y.value = 0;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
            break;
        case 1:
            turnSpeed = self->turnSpeed;
            if (turnSpeed >=
                ABS(TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed))) {
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F4794 */
void UpdateBlitzkrieg_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    BlitzkriegActorData *data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = BLITZKRIEG_ACTOR_DATA(self);
    g_blitzkriegVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimationFrame != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 64, 352, 0);
        }
    }
}

/* 0x800F48C0 */
void Blitzkrieg_Variant1_Init(Actor *self)
{
    BlitzkriegActorData *work = BLITZKRIEG_ACTOR_DATA(self);
    uint16_t floorHeight;
    int attached;
    Model *statue;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_blitzkriegVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    work->holdAnimationFrame = 1;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    statue = CreateStageModel();
    if (statue != 0) {
        statue->flags = 1;
        statue->type = 0x50;
        statue->subtype = 0;
        statue->variant = 0;
        statue->statsRow = 0;
        statue->spawnFlags |= 2;
        statue->spawn.owner = (EntityBody *)self;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F4A00 */
void Blitzkrieg_Variant1_TurnAroundOnCue5(Actor *self, EventScene *scene)
{
    if (scene->cue == 5) {
        self->rotation.heading += ANGLE_180;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -10240);
        BLITZKRIEG_ACTOR_DATA(self)->holdAnimationFrame = 0;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4A58 */
void Blitzkrieg_Variant1_FreezeAnimationOnCue6(Actor *self, EventScene *scene)
{
    if (scene->cue == 6) {
        BLITZKRIEG_ACTOR_DATA(self)->holdAnimationFrame = 1;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4A80 */
void Blitzkrieg_Variant1_ResumeAnimationOnCue7(Actor *self, EventScene *scene)
{
    if (scene->cue == 7) {
        BLITZKRIEG_ACTOR_DATA(self)->holdAnimationFrame = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4AA4 */
void Blitzkrieg_Variant1_WaitForCue8(Actor *self, EventScene *scene)
{
    if (scene->cue == 8) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F49A0 */
void Blitzkrieg_Variant1_RunSceneSteps(Actor *self)
{
    g_blitzkriegSceneSteps[self->step](self, &g_eventScene);
}

/* 0x800F298C */
void Blitzkrieg_ChargeUnderground(Actor *self)
{
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            g_blitzkriegData->extra.timer = (NEXT_RANDOM2() & 0x1f) + 48;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->headPitchData.speedLimit = -640;
            self->acceleration.z = -72;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 128;
            self->phase++;
        case 1:
            TurnEntityToward((EntityBody *)self, (uint32_t)g_blitzkriegData->headingToPlayer, (int)self->turnSpeed);
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (g_blitzkriegData->playerDistance < 1024) {
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (0x400000 < self->position.components.x.parts.units * self->position.components.x.parts.units +
                               self->position.components.z.parts.units * self->position.components.z.parts.units) {
                Blitzkrieg_SetupSharedMotion(self, 3);
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    Blitzkrieg_MoveWithSharedLevel(self);
}
