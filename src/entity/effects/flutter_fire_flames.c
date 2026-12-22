#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_flames.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "models_props.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800EF6A0 */
FlameTexture g_flutterFireFlameTextures[4] = {
    { 0x2e, 0x7c93, 1, 0 },
    { 0x4e, 0x7c93, 1, 0 },
    { 0x2e, 0x7c93, 1, 0 },
    { 0x4e, 0x7c93, 1, 0 },
};

/* 0x800EF6C0 */
FlutterFlameFrame g_flutterFireFlameFrames[4][64] = {
    {
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 238 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 238 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 238 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 238 },
        { 0x2c808080, 48, 0, 95, 47, 4, 0, 4, 238 },
        { 0x2c808080, 48, 0, 95, 47, 4, 0, 4, 238 },
        { 0x2c808080, 48, 0, 95, 47, 4, 0, 4, 238 },
        { 0x2c808080, 48, 0, 95, 47, 4, 0, 4, 238 },
        { 0x2c7a7a7a, 96, 0, 143, 47, 4, 0, 4, 238 },
        { 0x2c747474, 96, 0, 143, 47, 4, 0, 4, 238 },
        { 0x2c6d6d6d, 96, 0, 143, 47, 4, 0, 4, 238 },
        { 0x2c686868, 96, 0, 143, 47, 4, 0, 4, 238 },
        { 0x2c626262, 144, 0, 191, 47, 4, 0, 4, 238 },
        { 0x2c5c5c5c, 144, 0, 191, 47, 4, 0, 4, 238 },
        { 0x2c565656, 144, 0, 191, 47, 4, 0, 4, 238 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 238 },
        { 0x2c4a4a4a, 0, 48, 47, 95, 4, 0, 4, 238 },
        { 0x2c444444, 0, 48, 47, 95, 4, 0, 4, 238 },
        { 0x2c3d3d3d, 0, 48, 47, 95, 4, 0, 4, 238 },
        { 0x2c383838, 0, 48, 47, 95, 4, 0, 4, 238 },
        { 0x2c323232, 48, 48, 95, 95, 4, 0, 4, 238 },
        { 0x2c2c2c2c, 48, 48, 95, 95, 4, 0, 4, 238 },
        { 0x2c262626, 48, 48, 95, 95, 4, 0, 4, 238 },
        { 0x2c202020, 48, 48, 95, 95, 4, 0, 4, 238 },
        { 0x2c1a1a1a, 96, 48, 143, 95, 4, 0, 4, 238 },
        { 0x2c141414, 96, 48, 143, 95, 4, 0, 4, 238 },
        { 0x2c1d1d1d, 96, 48, 143, 95, 4, 0, 4, 238 },
        { 0x2c181818, 96, 48, 143, 95, 4, 0, 4, 238 },
        { 0x2c121212, 144, 48, 191, 95, 4, 0, 4, 238 },
        { 0x2c0c0c0c, 144, 48, 191, 95, 4, 0, 4, 238 },
        { 0x2c060606, 144, 48, 191, 95, 4, 0, 4, 238 },
        { 0x2c010101, 144, 48, 191, 95, 4, 0xff, 4, 238 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0xff, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0xff, 4, 19 },
    },
    {
        { 0x2c808080, 0, 0, 47, 47, 6, 0, 4, 1 },
        { 0x2c7d7d7d, 0, 0, 47, 47, 6, 0, 4, 1 },
        { 0x2c7a7a7a, 0, 0, 47, 47, 6, 0, 4, 1 },
        { 0x2c777777, 0, 0, 47, 47, 6, 0, 4, 1 },
        { 0x2c747474, 0, 0, 47, 47, 6, 0, 4, 1 },
        { 0x2c717171, 0, 0, 47, 47, 6, 0, 4, 1 },
        { 0x2c707070, 48, 0, 95, 47, 6, 0, 4, 1 },
        { 0x2c6d6d7d, 48, 0, 95, 47, 6, 0, 4, 1 },
        { 0x2c6a6a6a, 48, 0, 95, 47, 6, 0, 4, 1 },
        { 0x2c676767, 48, 0, 95, 47, 6, 0, 4, 1 },
        { 0x2c646464, 48, 0, 95, 47, 6, 0, 4, 1 },
        { 0x2c616161, 48, 0, 95, 47, 6, 0, 4, 1 },
        { 0x2c606060, 96, 0, 143, 47, 6, 0, 4, 1 },
        { 0x2c5d5d5d, 96, 0, 143, 47, 6, 0, 4, 1 },
        { 0x2c5a5a5a, 96, 0, 143, 47, 6, 0, 4, 1 },
        { 0x2c575757, 96, 0, 143, 47, 6, 0, 4, 1 },
        { 0x2c545454, 96, 0, 143, 47, 6, 0, 4, 1 },
        { 0x2c515151, 96, 0, 143, 47, 6, 0, 4, 1 },
        { 0x2c505050, 144, 0, 191, 47, 6, 0, 4, 1 },
        { 0x2c4d4d4d, 144, 0, 191, 47, 6, 0, 4, 1 },
        { 0x2c4a4a4a, 144, 0, 191, 47, 6, 0, 4, 1 },
        { 0x2c474747, 144, 0, 191, 47, 6, 0, 4, 1 },
        { 0x2c444444, 144, 0, 191, 47, 6, 0, 4, 1 },
        { 0x2c414141, 144, 0, 191, 47, 6, 0, 4, 1 },
        { 0x2c404040, 0, 48, 47, 95, 6, 0, 4, 1 },
        { 0x2c3d3d3d, 0, 48, 47, 95, 6, 0, 4, 1 },
        { 0x2c3a3a3a, 0, 48, 47, 95, 6, 0, 4, 1 },
        { 0x2c373737, 0, 48, 47, 95, 6, 0, 4, 1 },
        { 0x2c343434, 0, 48, 47, 95, 6, 0, 4, 1 },
        { 0x2c313131, 0, 48, 47, 95, 6, 0, 4, 1 },
        { 0x2c303030, 48, 48, 95, 95, 6, 0, 4, 1 },
        { 0x2c2d2d2d, 48, 48, 95, 95, 6, 0, 4, 1 },
        { 0x2c2a2a2a, 48, 48, 95, 95, 6, 0, 4, 1 },
        { 0x2c272727, 48, 48, 95, 95, 6, 0, 4, 1 },
        { 0x2c242424, 48, 48, 95, 95, 6, 0, 4, 1 },
        { 0x2c212121, 48, 48, 95, 95, 6, 0, 4, 1 },
        { 0x2c202020, 96, 48, 143, 95, 6, 0, 4, 1 },
        { 0x2c1d1d1d, 96, 48, 143, 95, 6, 0, 4, 1 },
        { 0x2c1a1a1a, 96, 48, 143, 95, 6, 0, 4, 1 },
        { 0x2c171717, 96, 48, 143, 95, 6, 0, 4, 1 },
        { 0x2c141414, 96, 48, 143, 95, 6, 0, 4, 1 },
        { 0x2c111111, 96, 48, 143, 95, 6, 0, 4, 1 },
        { 0x2c101010, 144, 48, 191, 95, 6, 0, 4, 1 },
        { 0x2c0d0d0d, 144, 48, 191, 95, 6, 0, 4, 1 },
        { 0x2c0a0a0a, 144, 48, 191, 95, 6, 0, 4, 1 },
        { 0x2c070707, 144, 48, 191, 95, 6, 0, 4, 1 },
        { 0x2c040404, 144, 48, 191, 95, 6, 0, 4, 1 },
        { 0x2c010101, 144, 48, 191, 95, 6, 0xff, 4, 1 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },     { 0x2c808080, 0, 0, 47, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },    { 0x2c707070, 48, 0, 95, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },   { 0x2c606060, 96, 0, 143, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },  { 0x2c505050, 144, 0, 191, 47, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },    { 0x2c404040, 0, 48, 47, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },   { 0x2c303030, 48, 48, 95, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },  { 0x2c202020, 96, 48, 143, 95, 4, 0, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0xff, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 },
        { 0x2c101010, 144, 48, 191, 95, 4, 0, 4, 19 }, { 0x2c101010, 144, 48, 191, 95, 4, 0xff, 4, 19 },
    },
};

/* 0x800F02C0 */
uint16_t g_flutterFireFlameStartSizes[4] = { 32, 32, 96, 32 };

/* 0x800F02C8 */
uint16_t g_flutterFireFlameRiseSpeeds[4] = { 10, 5, 2, 5 };

/* 0x800F02D0 */
uint16_t g_flutterFireFlameIntervals[4] = { 6, 12, 1, 32 };

/* 0x800EB350 */
void FlutterFireFlames_Init(Model *self)
{
    FlutterFlameWork *flames = MODEL_FLUTTER_FLAMES(self);
    uint8_t *blinkTimer = &flames->blinkTimer;
    self->flags &= ~ENTITY_VISIBLE;
    FillWordRangeWithFF((uint8_t *)&flames->particles[0], blinkTimer);
    NEXT_RANDOM2();
    self->spawn.settings.spawnSetting2 = (uint8_t)(g_randomSeed % g_flutterFireFlameIntervals[self->variant]);
    flames->blinkTimer = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800FC268 */
void RuinsItemPickup_WaitToBeTaken(Model *self)
{
    RuinsKeyData *data = (RuinsKeyData *)&self->data;
    ShortVector center;

    if (self->variant == 0) {
        if ((data->activity.collision.flags & HIT_TOUCH) != 0) {
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            BeginDialogueWithEntity((EntityBody *)self, 0x20022, 0,
                                    (short)(signed char)self->spawn.settings.spawnSetting2);
            SetGameFlag((uint16_t)self->spawn.values.spawnValue2);
            RemoveModelState(self);
            return;
        }
    } else {
        if (IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            BeginDialogueWithEntity((EntityBody *)self, 0x20022, 0,
                                    (short)(signed char)self->spawn.settings.spawnSetting2);
            SetGameFlag((uint16_t)self->spawn.values.spawnValue2);
            RemoveModelState(self);
            return;
        }
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
        self->rotation.heading += 32;
    }
    data->activity.collision.x = self->previousPosition.x.parts.units;
    data->activity.collision.z = self->previousPosition.z.parts.units;
    data->activity.collision.flags = 0;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &data->activity.collision, (uint32_t)(uint8_t)self->index << 24 | 0x600019, HIT_ATTACK);
}

/* 0x800EB784 */
void FlutterFireFlames_DrawSprite(Model *self, FlutterFlameParticle *flame)
{
    FlutterFlameFrame *frame;
    uint32_t *packet;
    frame = &g_flutterFireFlameFrames[self->variant][flame->frame];
    g_workPoint.parts.x =
        ((int32_t)((uint32_t)(*(uint8_t *)&flame->xOffset) << 24) >> 23) + self->position.components.x.parts.units;
    g_workPoint.parts.y = flame->yOffset + self->position.components.y.parts.units;
    g_workPoint.parts.z =
        ((int32_t)((uint32_t)(*(uint8_t *)&flame->zOffset) << 24) >> 23) + self->position.components.z.parts.units;
    packet = g_nextEffectPacket;
    packet[1] = frame->color | (uint32_t)g_flutterFireFlameTextures[self->variant].semiTransparent << 25;
    packet[2] = g_workPointWord;
    packet[4] = g_workPoint.parts.z;
    packet[3] = (uint32_t)g_flutterFireFlameTextures[self->variant].clut << 16 | ((uint32_t)frame->v0 << 8) | frame->u0;
    packet[5] =
        (uint32_t)g_flutterFireFlameTextures[self->variant].texturePage << 16 | ((uint32_t)frame->v0 << 8) | frame->u1;
    packet[7] = ((uint32_t)frame->v1 << 8) | frame->u0;
    packet[9] = ((uint32_t)frame->v1 << 8) | frame->u1;
    packet[6] = (uint32_t)flame->phase << 20 | (uint16_t)flame->size;
    packet[8] = 0;
    g_nextEffectPacket += 10;
}

/* 0x800EB4B8 */
short FlutterFireFlames_UpdateParticles(Model *self)
{
    uint32_t count;
    uint32_t kind;
    uint32_t random;
    uint32_t randomOffset;
    int yOffset;
    uint16_t size;
    FlutterFlameParticle(*particles)[18];
    short i;
    FlutterFlameParticle *flame;
    FlutterFlameParticle *newFlame;
    FlutterFlameParticle *newParticle;
    FlutterFlameFrame *frame;
    count = 0;
    particles = &MODEL_FLUTTER_FLAMES(self)->particles;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        if (self->variant == 1 && (signed char)self->spawn.settings.spawnSetting3 != 0) {
            self->spawn.settings.spawnSetting2 = 0;
        }
        kind = self->variant;
        if ((signed char)self->spawn.settings.spawnSetting2 >= (int)g_flutterFireFlameIntervals[kind]) {
            self->spawn.settings.spawnSetting2 = 0;
            for (i = 0; i < 18; i++) {
                newFlame = &(*particles)[i];
                if (newFlame->frame == 255) {
                    switch (self->variant) {
                        case 0:
                            random = g_randomSeed;
                            random = g_randomSeed = NEXT_RANDOM_SEED2(random);
                            newFlame->xOffset = 16 - ((uint8_t)random & 0x1f);
                            randomOffset = g_randomSeed;
                            yOffset = -((randomOffset >> 5) & 7);
                            randomOffset >>= 8;
                            randomOffset &= 0x1f;
                            randomOffset = 16 - randomOffset;
                            newFlame->yOffset = yOffset;
                            newFlame->zOffset = randomOffset;
                            break;
                        case 1:
                            random = g_randomSeed;
                            random = g_randomSeed = NEXT_RANDOM_SEED2(random);
                            newFlame->xOffset = 16 - ((uint8_t)random & 0x1f);
                            randomOffset = g_randomSeed;
                            yOffset = -((randomOffset >> 5) & 7);
                            randomOffset >>= 8;
                            randomOffset &= 0x1f;
                            randomOffset = 16 - randomOffset;
                            newFlame->yOffset = yOffset;
                            newFlame->zOffset = randomOffset;
                            break;
                        case 3:
                            random = g_randomSeed;
                            random = g_randomSeed = NEXT_RANDOM_SEED2(random);
                            newFlame->xOffset = 16 - ((uint8_t)random & 0x1f);
                            randomOffset = g_randomSeed;
                            yOffset = -((randomOffset >> 5) & 7);
                            randomOffset >>= 8;
                            randomOffset &= 0x1f;
                            randomOffset = 16 - randomOffset;
                            newFlame->yOffset = yOffset;
                            newFlame->zOffset = randomOffset;
                            break;
                    }
                    newParticle = &(*particles)[i];
                    size = g_flutterFireFlameStartSizes[self->variant];
                    newParticle->frame = 0;
                    random = g_randomSeed;
                    newParticle->size = size;
                    random = g_randomSeed = NEXT_RANDOM_SEED2(random);
                    newParticle->phase = random;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 18; i++) {
        flame = &(*particles)[i];
        if (flame->frame != 0xff) {
            count++;
            frame = &g_flutterFireFlameFrames[self->variant][flame->frame];
            flame->size += (signed char)frame->sizeStep;
            flame->phase += frame->phaseStep;
            flame->yOffset -= g_flutterFireFlameRiseSpeeds[self->variant];
            FIEffectPlace(g_nextEffectPacket, i, flame->frame == 0); /* frame interpolation */
            FlutterFireFlames_DrawSprite(self, flame);
            if (frame->nextFrame == 0xff) {
                flame->frame = 255;
            } else {
                flame->frame++;
            }
        }
    }
    return (short)count;
}

/* 0x800EB480 */
void FlutterFireFlames_EmitParticlesUntilGone(Model *self)
{
    if (FlutterFireFlames_UpdateParticles(self) == 0)
        RemoveModel(self);
}

extern ModelFunc g_flutterFireFlamesStates[];

/* 0x800EB314 */
void UpdateFlutterFireFlames(Model *self)
{
    ENTITY_HANDLER(self, g_flutterFireFlamesStates, state)(self);
}

extern ModelFunc g_ruinsItemPickupStates[];

/* 0x800FC1B8 */
void UpdateRuinsItemPickup(Model *self)
{
    ENTITY_HANDLER(self, g_ruinsItemPickupStates, state)(self);
}

/* 0x800EB400 */
void FlutterFireFlames_EmitParticlesBlinking(Model *self)
{
    FlutterFlameWork *flames = MODEL_FLUTTER_FLAMES(self);
    self->spawn.settings.spawnSetting2++;
    if (++flames->blinkTimer >= 32) {
        flames->blinkTimer = 0;
        self->spawn.settings.spawnSetting3 ^= 1;
    }
    FlutterFireFlames_UpdateParticles(self);
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        ENTITY_START_STATE(self, 2);
    }
}
