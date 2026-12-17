#pragma once

#include "game_platform/frame_interpolation/frame_interpolation.h"

#include "game_platform/debug/crash_report.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/drawing/packet_memory.h"
#include "game_platform/drawing/ps1_gpu.h"
#include "game_platform/game_frame.h"
#include "game_platform/objects.h"
#include "game_platform/game_objects.h"
#include "game_platform/game_prefix.h"
#include "game_platform/frame_interpolation/scene_math.h"
#include "game_platform/debug/spawn_menu.h"

#include <algorithm>
#include <array>
#include <climits>
#include <concepts>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <map>
#include <set>
#include <span>
#include <tuple>
#include <unordered_map>

extern "C" {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
#include "actor_animation_views.h"
#include "animation_playback.h"
#include "background_layers.h"
#include "camera.h"
#include "colors.h"
#include "entity_model_parts.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "frame_counter.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "libgte.h"
#include "map_drawing.h"
#include "map_render_state.h"
#include "map_streams.h"
#include "map_tile_work.h"
#include "model_drawing.h"
#include "model_resource.h"
#include "render_functions.h"
#include "saul_kada_scene_colors.h"
#include "scene_event_control.h"
#include "scene_geometry_packets.h"
#include "sera_black_hole.h"
#include "sera_laser_beam.h"
#include "shield_arm_drawing.h"
#include "sky_effects.h"
#include "texture_pages.h"
#ifdef _MSC_VER
#pragma warning(pop)
#endif

// ratan2's angles in 4096ths of a turn for 1024 slopes from 0 to 1
extern int16_t ratan_tbl[1025];

// Declared only in the game's own files
extern uint32_t g_lightPattern[64];
extern uint32_t g_zetsabreBeamColors[16];
}

namespace frame_interpolation {

using namespace ps1_gpu;
using namespace scene_math;
using game_display::kFrameHeight;
using game_display::kFrameWidth;

// The game's view matrix (its turn in 4096ths) and the projection
struct Camera {
    int16_t turn[9];
    int32_t place[3];
    int h, center_x, center_y, near_z;
    uint8_t far_color[3];
    uint8_t map_scale_shift;
};

// A part's turn, size and place at both ends. rounding is each end's matrix less the one rebuilt from them, so both
// ends match the game's.
struct PartPath {
    bool moves = false;
    bool turns = false;  // else it takes the frame drawn's turn at once
    float frames = 1;  // between the two poses, more when the frames between didn't draw it
    Quaternion turn[2];
    float scale[2][3];
    float place[2][3];
    float rounding[2][9];
};

struct Part {
    int kind;
    // Where the game keeps the part's turn, which tells it from the model's other parts. The game leaves out hidden
    // parts and may swap the mesh on a joint.
    const void* joint;
    const uint32_t* mesh;
    const uint8_t* model_data;
    int16_t turn[9];   // in the world, in 4096ths, with the model's size in it
    int16_t place[3];
    uint32_t textures[4];
    uint32_t flags;    // g_modelDrawFlags
    uint32_t default_color;
    uint16_t extra_uv, extra_page;  // the eyes' and mouth's frames, added to texture coordinates and texture pages
    uint32_t corners;
    // Where the corners' colors start in the frame's list. Each word's top byte is the corner's sharing code, except
    // for MegaMan's, whose codes follow his colors.
    size_t colors;
    PartPath path;

    // Drawn in its corners' own colors
    bool own_colors() const { return (flags & 3) == 1; }
    bool shares_corners() const { return (flags & 4) != 0; }
};

struct ModelKey {
    const void* owner = nullptr;
    uint32_t generation = 0;  // how many times the owner was made anew or put somewhere at once
    uint32_t count = 0;       // how many of the owner's models came before it in the frame
    bool operator==(const ModelKey& other) const
    {
        return owner == other.owner && generation == other.generation && count == other.count;
    }
};

struct ModelKeyHash {
    size_t operator()(const ModelKey& key) const
    {
        return std::hash<const void*>()(key.owner) ^ (size_t(key.generation) * 0x9E3779B9u) ^
               (size_t(key.count) * 0x85EBCA77u);
    }
};

struct ModelParts {
    Camera camera;
    size_t first_part;
    size_t part_count;
    const uint8_t* first;  // its first packet, which says when it was drawn
    ModelKey key;
    // The frame's camera it was drawn with, 0 for the one before the game's update, 1 for the last, -1 for its own
    int role = -1;
    bool paired = false;  // a frame shortly before drew it too, with some of the same parts
    size_t first_polygon = 0;  // where its polygons start in the frame's shared planes
};

// The models' places are larger than the map's by the map's scale. The target is lowered by the camera's shake; angles
// are in 4096ths of a turn.
struct ViewCamera {
    bool known = false;
    int16_t turn[9] = {};
    int32_t models_place[3] = {}, map_place[3] = {};
    int map_scale_shift = 0;
    int h = 0, center_x = 0, center_y = 0;
    bool orbit = false;
    bool scene = false;  // a scene's camera, which sets its shots directly
    int32_t target[3] = {};
    int32_t distance = 0;
    int32_t angles[3] = {};
    int32_t shake = 0;
    // How far a scene's camera stood past the whole units it was placed at, and how far its distance, yaw and pitch
    // (in 4096ths of a turn) lay past what SetOrbitCamera was given, so the frames between game frames go smoothly.
    float fraction[3] = {};
    float pose_fraction[3] = {};
};

// As the map drawers drew it
struct MapDraw {
    int kind;  // MAP_DRAW_*
    int16_t turn[9];   // the chip's turn and place, which are the camera's
    int32_t place[3];
    int h, center_x, center_y;
    uint8_t far_color[3];
    uint8_t map_scale_shift;
    uint16_t near_distance;
    uint16_t light_distance, light_scroll_x, light_scroll_z;  // the light that ripples over the map
    int16_t frame_counter;
    bool color_hook;  // UpdateSaulKadaRuinsSceneColors, the lava's glow
    int16_t cell_x, cell_z, attr;
    int16_t heights[4];
    uint32_t shades;
    uint32_t tile_uvs;
    uint32_t quarter_textures;  // the tile's word in the second half of the map's texture table
    uint16_t page;
    const uint32_t* strips;
    const uint32_t* defs;
    const uint32_t* pages;
    uint8_t groups;
    uint32_t group_flags;
    int shift;
    int16_t origin[3];
    // Where MegaMan is, for drawing see-through what hides him
    int player_depth;
    int16_t player_top_x, player_top_y, player_bottom_x, player_bottom_y;
    uint16_t split_distance;  // a polygon list's big polygons nearer than this are cut into 4
    size_t first_polygon;     // where a piece's polygons start in the frame's shared planes
};

// As DrawBackgroundLayers drew it, with x and y in 16.16 pixels. The camera target's height bends a curved layer.
struct LayerDraw {
    const void* layer;
    bool curved;
    int32_t x, y;
    int16_t height, columns, rows;
    uint16_t texture_page, tpage;
    uint32_t color;
    uint8_t semi_transparent, blend_mode;
    const uint32_t* tiles;
    int camera_target_y;
    int extra_width;
    // y with the fraction of a pixel the projection of its point rounded off, for a layer that follows the camera
    int32_t smooth_y;
};

// As DrawEffectPackets drew the effect queue
struct EffectPass {
    Camera camera;
    int point_distance;
};

// As DrawEffectPackets found it, before writing over it. A sprite's packet is the item itself, an arc's drawing
// mode too.
struct EffectDraw {
    size_t pass;
    const uint32_t* address;
    size_t words;
    const uint8_t* first;
    const uint8_t* end;
    // count and count_before are how many of its kind its object queued in this frame and the one before
    const void* owner = nullptr;
    uint32_t generation = 0;
    int turn = -1;
    int before = -1;
    int count = 0, count_before = 0;
    int kept_place = -1;   // which of its object's own places it shows
    bool starts = false;  // a new one starts in that place in this frame
    // For arcs at a screen place, their middle and distance (0 without a stored point in front of the camera), and in
    // role the camera the effect used, 0 before the game's camera update
    float screen[3] = {};
    int role = 1;
    bool fades_in = false;  // left behind by a newer one where it is, so it comes up from nothing between frames
    bool colors_jumped = false;
    bool size_jumped = false;
    bool carried = false;  // made anew around its object each frame (FIEffectsCarried)
};

// As DrawLockOnReticle drew them; the point is scaled up by the map's scale
struct LockOnDraw {
    int16_t point[3];
    int inner, outer;
    uint32_t mode, color;
    Camera camera;
    int point_distance;
    int target, timer;  // MegaMan's lockOnIndex and lockOnSoundTimer
};

// An object's turn in the game's update. What it queued for the effect pass lies between the queue's end when its turn
// began and when it ended.
struct ObjectTurn {
    const void* owner;
    uint32_t generation;
    const uint8_t* first;
    const uint8_t* end;
    const uint8_t* pulse_first;  // the same in the pulsing shapes' list
    const uint8_t* pulse_end;
    const uint8_t* packets_first = nullptr;  // the run of the packet area it wrote
    const uint8_t* packets_end = nullptr;
    int place_kind = 0;  // TURN_PLACE_FIXED or TURN_PLACE_WHOLE, 0 for none
    bool placed = false;
    float place[3] = {};  // at the end of its turn
    bool paired = false;  // with its turn in the frame before
    float came[3] = {};   // how far it was then from where it is now, in the world
    const char* list = "";
    int index = -1;
    uintptr_t update = 0;
    // random means it drew random numbers between its points, so they mean nothing from one frame to the next.
    // points_before is -1 unless the turn pairs with the frame before's.
    size_t points_first = 0, points_end = 0;
    bool random = false;
    uint32_t seeds[2] = {};
    long points_before = -1;
    size_t points_before_end = 0;
    size_t points_paired = 0;
};

// Stored as whole pixels during an object's turn. A distance of 0 or less is behind the camera, and role 0 is before
// the game's camera update. piece is the part of the object's drawing it belongs to (FIPointPiece), -1 for none.
struct StoredPoint {
    const void* stored;
    uint32_t position;
    float x, y, distance;
    uint32_t turn;
    uint8_t role;
    int32_t piece;
    bool starts;  // the piece is new in this frame
};

// A run of the packet area that an object wrote in its turn
struct PacketOwner {
    const uint8_t* first;
    const uint8_t* end;
    size_t turn;
};

// As DrawPulsingShapes drew the pulsing shapes
struct PulsingPass {
    Camera camera;
    int draw_distance;
    uint16_t frame_counter;
};

// As DrawPulsingShapes found it; turn is the one its glow's sprite is queued in
struct PulsingDraw {
    size_t pass;
    size_t words;
    const uint8_t* first;
    const uint8_t* end;
    const void* owner = nullptr;
    uint32_t generation = 0;
    int before = -1;
    size_t turn = 0;
};

// What each effect remade on its own keeps of how it was drawn; before is the frame before's drawing it goes from
struct RemadeDraw {
    Camera camera;
    const uint8_t* first = nullptr;
    const uint8_t* end = nullptr;
    const void* owner = nullptr;
    uint32_t generation = 0;
    int before = -1;
};

struct SparkRay {
    int16_t start[4];
    int16_t end[4];
};

// As DrawHitSparks drew it; its rays are in the frame's list
struct HitSparksDraw : RemadeDraw {
    int point_distance;
    uint32_t brightness;
    size_t first_ray, rays = 0;
};

struct TrailPoint {
    int history_place;
    int16_t place[4];
};

// As DrawPlayerStatusTrails drew it; its points are in the frame's list, the newest first
struct TrailDraw : RemadeDraw {
    int point_distance;
    uint32_t mode;
    int32_t color_step;
    int count, width;
    size_t first_point, points = 0;
};

// Angles in 4096ths of a turn
struct BurstRay {
    uint16_t start, end;
    uint32_t color;
    int16_t height;
};

// As DrawRandomParticleQuads drew it (Sera's teleport flash); it fades in as the frame before's fades out
struct RayBurstDraw : RemadeDraw {
    int16_t place[4];
    uint32_t brightness;
    size_t first_ray, rays = 0;
};

// As UpdateBlastRing drew it; steps holds each band's random step of its height
struct BlastRingDraw : RemadeDraw {
    int16_t place[4];
    int radius, height;
    uint32_t color;
    bool downward;
    uint8_t steps[16] = {};
    int bands = 0;
};

// As SeraTeleportLight drew it, with the colors of every 8th strip
struct TeleportLightDraw : RemadeDraw {
    int16_t place[4];
    int16_t pitch;
    int length;
    uint32_t colors[8];
    uint16_t frame_counter;
    int farthest;
};

// As DrawGroundShockwave drew it; its place in whole units
struct GroundShockwaveDraw : RemadeDraw {
    int16_t place[4];
    int radius, band_height, time_left;
    uint16_t texture_page, palette, brightness, scroll_speed;
    uint16_t frame_counter;
    int farthest;
};

// As DrawDrillArmSpin drew it; seed is the random seed its rings' sizes and grays come from
struct DrillSpinDraw : RemadeDraw {
    int16_t turn[4];
    int16_t hand[4];
    int brightness;
    uint32_t seed;
};

// As DrawCrusherBlastMesh drew them; counter is the frame counter's low byte
struct CrusherRingsDraw : RemadeDraw {
    int16_t place[4];
    int16_t turns[3][4];
    int radius, time_left;
    uint8_t counter;
};

struct SprayStreak {
    int drop;
    int16_t from[3], to[3];
    int life;
};

// As DrawAquaBlasterStreamTrail drew it
struct SprayDraw : RemadeDraw {
    size_t first_streak, streaks = 0;
    int farthest;
};

// As Stage01_DrawBackgroundTiles or Stage01_DrawMarkers drew them
struct WorldMapDraw : RemadeDraw {
    int16_t scroll[2];
};

// As DrawBackgroundGradient drew it; y is the line that picked its first band
struct GradientDraw : RemadeDraw {
    const uint32_t* colors;
    int y;
    int extra_width;
};

// A band of the Forbidden Island storm's backdrop, as its three backdrop drawers draw it; texture_mask says which of
// the texture's columns repeat
struct StormBandDraw : RemadeDraw {
    int16_t scroll;
    bool rightward;
    uint8_t texture_mask;
};

// As Rainbow_Draw drew it; MegaMan's height lowers it
struct RainbowDraw : RemadeDraw {
    int32_t place[3];
    int player_height;
    int extra_width;
};

// As DrawScrollingBackground drew it. The counter and the frame's ticks set how far its pattern has slid.
struct ScrollingBackgroundDraw : RemadeDraw {
    uint8_t counter = 0;
    int ticks = 0;
    int extra_width = 0;
};

struct WeatherParticle {
    int particle;         // one of the 32
    int16_t x, y, depth;  // x across in the PS1's 360 pixels from the middle
    bool started;         // started over somewhere else this frame
};

// As WeatherParticles_MoveAndDraw drew it
struct WeatherDraw : RemadeDraw {
    size_t first_particle, particles = 0;
    int extra_width;
};

// As UpdateSnowstormOverlay drew it, with x and y its drift plus the camera's turn and pitch
struct SnowstormDraw : RemadeDraw {
    int x, y;
    int amp, middle_shade;
    bool mirror_u, mirror_v;
    int place;
    int extra_width;
};

// As DrawSpinningScreenWipe drew it
struct SpinningWipeDraw : RemadeDraw {
    int elapsed;
    int screen_mode;
};

// As RippleWeaponEffect_DrawShockwaveRipple drew a ring around its point on the screen
struct RippleDraw : RemadeDraw {
    int16_t center[2];
    int inner, outer;
    int shift;        // how many pixels across each piece reads the frame, toward the ring's middle
    int16_t frame_y;  // where the frame lies in video memory
    bool all_corners_held;  // with Bug fixes, where the original holds 3 of each piece's corners to the screen
    int extra_width;
};

// As DrawShadows drew it. The top bit of size picks its image and the top 4 bits of turn stretch it; spare is what
// the game leaves in its packet's last two words.
// Where a shadow lies and how large, as the game queued it
struct ShadowPose {
    int16_t size = 0;
    int16_t height = 0;
    int16_t place[3] = {};
    int16_t turn = 0;
    uint8_t map_scale_shift = 0;
};

struct ShadowDraw : RemadeDraw, ShadowPose {
    int count = 0;
    uint16_t spare[2] = {};
    bool too_high = false;  // the game draws none, since the floor under its caster lies more than 576 below
    // Its caster's last shadow and how many frames back that was, 0 for none
    ShadowPose earlier;
    int frames_back = 0;
};

// As GalgalfummiTongue_DrawGeometry drew it. The first segment's other end is a small ring of its own and the last
// one's ring is closed; joined is the ring it was joined to on the screen.
struct TongueDraw : RemadeDraw {
    int16_t place[4];
    int16_t turn[4];
    int radius, length;
    bool first_segment, last_segment;
    const void* parent;
    const void* joined_from;
    uint32_t joined[4];
    uint32_t colors[4];
    int farthest;
};

// As GeetzWingtipTrail_TrackAndDraw or DrawOwnerTrail drew it, its points in the frame's list newest first.
// first_depth and first_older_depth are the distances / 4 the game held for the first piece's newer and older ends before
// the pieces.
struct RibbonTrailDraw : RemadeDraw {
    int farthest;
    int size_step;
    int16_t first_depth, first_older_depth;
    size_t first_point, points = 0;
};

// As UpdateFingeriiChargeArcs drew them. bolt_length is the unit's setting x 16 and glow the color at the middle of
// each bolt's end. The ball is the glow around the unit, with its radius, turn and color.
struct ChargeArcsDraw : RemadeDraw {
    int16_t place[4];
    int bolt_length;
    uint32_t glow;
    uint8_t phase;
    uint8_t bolts = 0;
    uint32_t seeds[3];
    bool has_ball = false;
    int16_t ball_turn[3];
    int ball_radius;
    uint32_t ball_color;
};

// As DrawSeraBlackHole drew it; start and height in the world's units at the hole's distance
struct BlackHoleDraw : RemadeDraw {
    int16_t place[4];
    int start, height;
    bool outward;
    uint32_t frame_page;
    bool wide;
    int farthest;
};

// As DrawShiningLaserBeamGeometry drew it; its owner is the object whose turn drew it
struct LaserBeamDraw : RemadeDraw {
    int16_t place[4];
    int16_t turn[4];
    int level, rings;
    uint16_t frame_counter;
};

// As SeraLaserBeam_DrawBeam drew it, at its place in whole units with the angles it turns the beam by
struct SeraLaserBeamDraw : RemadeDraw {
    int16_t place[4];
    int16_t turn[4];
    int size, segments;
    uint16_t frame_counter;
};

// As DrawZetsabreBeam drew it. The trail's places and the blade's angles are kept newest first.
struct BladeArmBeamDraw : RemadeDraw {
    int length, size, farthest;
    uint16_t frame_counter;
    int16_t places[8][3];
    uint16_t pitch[8], yaw[8];
};

// As DrawShieldArmShield drew its pieces. center is MegaMan's first part, frame the shield's own count.
struct ShieldDraw : RemadeDraw {
    int16_t center[3];
    int radius;
    uint8_t frame;
    uint16_t frame_counter;
};

// As UpdateSpinningStarFlash drew it, at its point in whole units before the map's scale. width is what
// ProjectRenderVector measures there, turn the shapes' angle in 4096ths of a turn, and age its frames so far.
struct StarFlashDraw : RemadeDraw {
    int16_t place[3];
    int width;
    uint16_t turn;
    int16_t drift;
    uint16_t age;
    int farthest;
};

// As Stage52Unit_DrawRingColumn drew it, its rings' height and the lowest one's place in the map's scale
struct RingColumnDraw : RemadeDraw {
    int ring_height, first_height;
    uint16_t frame_counter;
    int farthest;
};

// As AttachedGlow_DrawTrail drew it, with its screen places of this frame and the 3 before, newest first, and the
// width ProjectRenderVector gave (reach) for the one it was asked for
struct GlowTrailDraw : RemadeDraw {
    int16_t place[3];
    int width, reach, farthest;
    uint32_t trail[4];
    int steps;
    uint32_t color;
};

struct Range {
    const uint8_t* first;
    const uint8_t* end;
    int item;
};

// A strip of texture the game scrolls by copying a window of a longer strip into place every (1 << shift) frames, the
// window counter >> shift rows in, repeating every `period` rows (AnimateDesertTexture). A rotated strip is its own
// rows going round, copied in two pieces (AnimateSaulKadaRuinsBTexture).
struct ScrolledCopy {
    const void* owner = nullptr;
    uint32_t generation = 0;
    int16_t from_x = 0, from_y = 0, to_x = 0, to_y = 0, width = 0, height = 0;
    int shift = 0, period = 0;
    unsigned counter = 0;
    bool rotated = false;
};

// The colors of each of the two palette strips (256 x 8 at lines 240 and 496)
constexpr int kPaletteStripColors = 256 * 8;
constexpr int kPaletteRows = 2 * kPaletteStripColors / 16;

// The rows a palette fade unit writes in a frame, as PaletteFade_BlendKeys works them out
struct PaletteFadeDraw {
    const void* owner = nullptr;
    uint32_t generation = 0;
    int row = 0, rows = 0;
    unsigned blend = 0;
    std::array<uint16_t, 256> from{}, to{};
};

struct GameFrame {
    std::vector<Item> items;
    std::vector<size_t> list_indexes;  // in model_parts, map or layers
    std::vector<ModelParts> model_parts;
    std::vector<Part> parts;
    std::vector<uint32_t> colors;
    // The shared plane of each model or map piece polygon's two triangles, numbered from 1, 0 for none
    std::vector<uint16_t> shared_planes;
    std::vector<MapDraw> map;
    std::vector<LayerDraw> layers;
    const uint8_t* layer_first = nullptr;  // the first packet of the layer being drawn
    // While the pass runs, the queue it reads, where its copy starts and whether the last item may still write
    std::vector<EffectPass> effect_passes;
    std::vector<EffectDraw> effects;
    std::vector<uint32_t> effect_words;
    const uint32_t* effect_queue = nullptr;
    size_t effect_copy = 0;
    bool effect_open = false;
    struct EffectPlace {
        const void* item;
        int place;
        bool starts;
    };
    std::vector<EffectPlace> effect_places;  // queue items and the places their objects keep them in
    std::vector<const void*> colors_jumped;  // queue items whose colors the game set outright
    std::vector<const void*> sizes_jumped;   // and whose sizes
    std::vector<std::pair<const void*, const void*>> carried_items;  // FIEffectsCarried's runs of queue items
    struct NewestFlash {
        const void* beam;
        const void* flash;
        uint32_t generation;
    };
    std::vector<NewestFlash> newest_flashes;
    std::vector<Range> ranges;  // every item's packets, by where they lie
    std::vector<ObjectTurn> turns;
    std::vector<size_t> open_turns;
    std::vector<LockOnDraw> lock_ons;
    // While the pass runs, the list it reads, where its copy starts and whether the last shape may still write
    std::vector<PulsingPass> pulsing_passes;
    std::vector<PulsingDraw> pulsings;
    std::vector<uint32_t> pulsing_words;
    const uint8_t* pulsing_list = nullptr;
    size_t pulsing_copy = 0;
    bool pulsing_open = false;
    std::vector<LaserBeamDraw> laser_beams;
    std::vector<SeraLaserBeamDraw> sera_laser_beams;
    std::vector<HitSparksDraw> hit_sparks;
    std::vector<SparkRay> spark_rays;
    std::vector<TrailDraw> trails;
    std::vector<TrailPoint> trail_points;
    std::vector<RayBurstDraw> ray_bursts;
    std::vector<BurstRay> burst_rays;
    std::vector<BlastRingDraw> blast_rings;
    std::vector<BlackHoleDraw> black_holes;
    std::vector<TeleportLightDraw> teleport_lights;
    std::vector<GroundShockwaveDraw> ground_shockwaves;
    std::vector<DrillSpinDraw> drill_spins;
    std::vector<CrusherRingsDraw> crusher_rings;
    std::vector<SprayDraw> sprays;
    std::vector<SprayStreak> spray_streaks;
    std::vector<WorldMapDraw> world_maps;
    std::vector<GradientDraw> gradients;
    std::vector<StormBandDraw> storm_bands;
    std::vector<RainbowDraw> rainbows;
    std::vector<WeatherDraw> weathers;
    std::vector<WeatherParticle> weather_particles;
    std::vector<SnowstormDraw> snowstorms;
    std::vector<SpinningWipeDraw> spinning_wipes;
    std::vector<RippleDraw> ripples;
    std::vector<ShadowDraw> shadows;
    std::vector<TongueDraw> tongues;
    std::vector<ScrollingBackgroundDraw> scrolling_backgrounds;
    std::vector<RibbonTrailDraw> ribbon_trails;
    std::vector<std::array<int16_t, 3>> ribbon_points;
    std::vector<ChargeArcsDraw> charge_arcs;
    std::vector<BladeArmBeamDraw> blade_arm_beams;
    std::vector<ShieldDraw> shields;
    std::vector<StarFlashDraw> star_flashes;
    std::vector<GlowTrailDraw> glow_trails;
    std::vector<RingColumnDraw> ring_columns;
    std::vector<ScrolledCopy> scrolled_copies;
    std::array<uint16_t, 2 * kPaletteStripColors> palettes{};  // the palette strips as uploaded for the frame
    std::vector<PaletteFadeDraw> palette_fades;
    // The fade in palette_fades whose colors each palette row was uploaded with, counted from 1, 0 for none
    std::array<int16_t, kPaletteRows> row_fades{};
    std::vector<PacketOwner> packet_owners;  // sorted by place in the packet area
    std::vector<PacketOwner> packet_runs;    // the same for every turn that wrote packets, moved or not
    // Without those of the models and of what is made here (while points_skipped is on)
    std::vector<StoredPoint> points;
    bool points_skipped = false;
    // Where each point starts from in the frames and how far it went since the game frame before, in the world
    std::vector<Vec3> point_starts, point_moves;
    std::vector<uint8_t> point_goes;
    std::vector<int32_t> point_partner;  // each point's partner among the frame before's points, -1 for none
    std::array<uint16_t, 32> fog_levels{};  // the area's fog table, by depth
    // The model being drawn, and where its packets start
    size_t first_part = 0;
    Camera camera{};
    const uint8_t* model_first = nullptr;
    // The map item being drawn
    const uint8_t* map_first = nullptr;
    bool fog_levels_read = false;

    // The camera before the game's camera update, which its objects drew with, and the last one, which the map,
    // MegaMan and the effects' pass drew with. Packets from packets_start to update_mark were written before it.
    ViewCamera cameras[2];
    bool camera_updated = false;
    const uint8_t* packets_start = nullptr;
    const uint8_t* update_mark = nullptr;
    const uint8_t* effect_update_mark = nullptr;  // where the effect queue stood then
    ViewCamera made;  // the last camera SetOrbitCamera made
    int32_t shake = 0;
    bool scene_camera = false;
    unsigned area = 0;
    bool area_known = false;
    bool new_area = false;
    bool cut[2] = {};
    bool camera_snapped = false;  // the game put this frame's camera somewhere at once (FICameraCut)
    // A scene camera's fractions past its whole units and its pose (FISceneCameraExact), for the view it made
    float scene_fraction[3] = {};
    float scene_pose_fraction[3] = {};
    // What a scene camera's straight glides dropped this frame (FISceneCameraGlide), the focus's and then the heading,
    // pitch and distance or the position's, in the game's units
    float scene_glide[2][3] = {};
    ViewCamera scene_fraction_view;
    // The scene camera as it was before the last command of its script this frame (FISceneCameraCommand)
    SceneCamera scene_camera_before{};
    bool scene_camera_kept = false;
    bool shifted = false;         // a walk-through exit moved everything by shift (FIAreaShift)
    int32_t shift[3] = {};

    void clear()
    {
        items.clear();
        list_indexes.clear();
        model_parts.clear();
        parts.clear();
        colors.clear();
        shared_planes.clear();
        map.clear();
        layers.clear();
        layer_first = nullptr;
        effect_passes.clear();
        effects.clear();
        effect_words.clear();
        effect_queue = nullptr;
        effect_copy = 0;
        effect_open = false;
        effect_places.clear();
        colors_jumped.clear();
        sizes_jumped.clear();
        carried_items.clear();
        newest_flashes.clear();
        ranges.clear();
        turns.clear();
        open_turns.clear();
        lock_ons.clear();
        pulsing_passes.clear();
        pulsings.clear();
        pulsing_words.clear();
        pulsing_list = nullptr;
        pulsing_copy = 0;
        pulsing_open = false;
        laser_beams.clear();
        sera_laser_beams.clear();
        hit_sparks.clear();
        spark_rays.clear();
        trails.clear();
        trail_points.clear();
        ray_bursts.clear();
        burst_rays.clear();
        blast_rings.clear();
        black_holes.clear();
        teleport_lights.clear();
        ground_shockwaves.clear();
        drill_spins.clear();
        crusher_rings.clear();
        sprays.clear();
        spray_streaks.clear();
        world_maps.clear();
        gradients.clear();
        storm_bands.clear();
        rainbows.clear();
        weathers.clear();
        weather_particles.clear();
        snowstorms.clear();
        spinning_wipes.clear();
        ripples.clear();
        shadows.clear();
        tongues.clear();
        scrolling_backgrounds.clear();
        ribbon_trails.clear();
        ribbon_points.clear();
        charge_arcs.clear();
        blade_arm_beams.clear();
        shields.clear();
        star_flashes.clear();
        glow_trails.clear();
        ring_columns.clear();
        scrolled_copies.clear();
        palette_fades.clear();
        row_fades.fill(0);
        packet_owners.clear();
        packet_runs.clear();
        points.clear();
        points_skipped = false;
        point_starts.clear();
        point_moves.clear();
        point_goes.clear();
        point_partner.clear();
        first_part = 0;
        model_first = nullptr;
        map_first = nullptr;
        fog_levels_read = false;
        cameras[0] = cameras[1] = made = ViewCamera{};
        camera_updated = false;
        packets_start = update_mark = effect_update_mark = nullptr;
        shake = 0;
        scene_camera = false;
        area_known = new_area = false;
        cut[0] = cut[1] = false;
        camera_snapped = false;
        scene_fraction_view = ViewCamera{};
        std::memset(scene_glide, 0, sizeof(scene_glide));
        scene_camera_kept = false;
        shifted = false;
        shift[0] = shift[1] = shift[2] = 0;
    }
};

struct Vertex {
    float x, y, z;  // in front of the camera
};

// The game's whole-number arithmetic (the PS1 library's ApplyMatrix and the chip's sums), or floats
struct View {
    bool exact;
    int16_t whole_turn[9];
    int32_t whole_place[3];
    float turn[9];
    float place[3];
};

// A part's corners and its model's shared corners are one list in the game, where shared corner k is the part's corner
// 126 - k.
constexpr int kSharedLast = 126;

constexpr int kListSize = 132;

struct ScreenPoint {
    float x, y;
};

// Where the corners lie in front of the camera and on the screen, and their distances. The parts share the places;
// each keeps its own corners' distances. The screen places' x and y lie apart, so reading a place just written
// doesn't wait for its two writes to land.
struct PartPoints {
    Vertex view[kListSize];
    float x[kListSize], y[kListSize];
    uint32_t chip[kListSize];  // where the chip puts it in whole pixels, which says what the PS1 leaves out
    float depth[kListSize];

    ScreenPoint at(uint32_t n) const { return {x[n], y[n]}; }
    void put(uint32_t n, ScreenPoint place)
    {
        x[n] = place.x;
        y[n] = place.y;
    }
};

struct FrameCamera {
    bool moves = false;
    float turn[9] = {};
    float models_place[3] = {}, map_place[3] = {};
    float shift_turn[9] = {};
    float shift_models[3] = {}, shift_map[3] = {};
};

// Points in the item's own units, before the map's scale; angles and turns in 64ths of a turn
struct EffectState {
    float world[3] = {};
    float size = 0, angle = 0;
    float radius[2] = {};
    float turn = 0;
};

// A point as the chip's RTPS leaves it, with the game's whole pixels, its float place and its distance, which the
// facing test and depth average read
struct GtePoint {
    uint32_t screen;
    float x, y;
    int32_t depth;
};

// A corner the game works out on the screen from `from`, which keeps that point's part of a pixel and its distance
inline GtePoint on_screen_from(const GtePoint& from, uint32_t screen)
{
    return {screen, from.x + float(int16_t(screen) - int16_t(from.screen)),
            from.y + float(int16_t(screen >> 16) - int16_t(from.screen >> 16)), from.depth};
}

int32_t to_int(double value);

// Twice the area of three points on the screen, by their float places, as the chip's NCLIP works it out
inline int gte_facing(float ax, float ay, float bx, float by, float cx, float cy)
{
    return to_int((by - cy) * ax + ((cy - ay) * bx + (ay - by) * cx));
}

// The chip's last 3 points and 4 distances
struct GteLastPoints {
    GtePoint points[3] = {};
    int32_t depths[4] = {};

    void push(const GtePoint& point)
    {
        points[0] = points[1];
        points[1] = points[2];
        points[2] = point;
        depths[0] = depths[1];
        depths[1] = depths[2];
        depths[2] = depths[3];
        depths[3] = point.depth;
    }

    int facing() const
    {
        return gte_facing(points[0].x, points[0].y, points[1].x, points[1].y, points[2].x, points[2].y);
    }

    // A quarter of the last 4 distances' average, the place in the 3D ordering table, as the chip's AVSZ4 works it out
    int average_place() const
    {
        return (depths[0] + depths[1] + depths[2] + depths[3]) >> 4;
    }
};

struct EffectKey {
    const void* owner;
    uint32_t generation;
    uint8_t kind;
    bool operator==(const EffectKey& other) const
    {
        return owner == other.owner && generation == other.generation && kind == other.kind;
    }
    bool operator<(const EffectKey& other) const
    {
        return std::tuple(uintptr_t(owner), generation, kind) <
               std::tuple(uintptr_t(other.owner), other.generation, other.kind);
    }
};

// An item of one of a frame's lists, by its object and kind
struct KeyedItem {
    EffectKey key;
    int item;
    bool operator<(const KeyedItem& other) const
    {
        return key < other.key || (key == other.key && item < other.item);
    }
};

// Sorts both lists, putting each key's items together in frame order, and calls each(now's items of a key, the frame
// before's items of that key) for every key in now. The second is empty when the frame before has none.
template <typename Each>
void each_key(std::vector<KeyedItem>& before, std::vector<KeyedItem>& now, Each each)
{
    std::sort(before.begin(), before.end());
    std::sort(now.begin(), now.end());
    auto run_end = [](const std::vector<KeyedItem>& list, size_t at, const EffectKey& key) {
        while (at < list.size() && list[at].key == key) {
            ++at;
        }
        return at;
    };
    for (size_t n = 0, b = 0; n < now.size();) {
        const EffectKey key = now[n].key;
        while (b < before.size() && before[b].key < key) {
            ++b;
        }
        const size_t n_end = run_end(now, n, key), b_end = run_end(before, b, key);
        each(std::span<const KeyedItem>(now.data() + n, n_end - n),
             std::span<const KeyedItem>(before.data() + b, b_end - b));
        n = n_end;
        b = b_end;
    }
}

// The PS1 library's ApplyMatrix, ApplyMatrixLV and RotMatrixZYX_gte worked out as the chip does but without it, so
// making the shapes leaves the game's chip as it was
void apply_matrix(const MATRIX& matrix, const int16_t* vector, int32_t* out);
void apply_matrix_lv(const MATRIX& matrix, const int32_t* vector, int32_t* out);
void rot_matrix_zyx(const int16_t* angles, MATRIX& matrix);

extern GameFrame g_game_frames[3];
extern int g_building, g_drawn, g_before;
extern float g_progress;
extern FrameCamera g_frames[2];
// The chip's last point stored as whole pixels, with its exact y
struct LastStoredPoint {
    uint32_t position;
    float y;
    bool exact;
};
extern LastStoredPoint g_last_stored_point;
extern bool g_round_rings;

const uint8_t* next_packet();
// The effect queue's next free place
const uint8_t* effect_queue_end();
const uint8_t* pulsing_shapes_end();
Camera current_camera();
MapDraw current_map_draw(int kind);
View gte_view(const int16_t* turn, const int32_t* place, bool exact);
View part_view(const Camera& camera, const Part& part, bool exact);
// One of a corner's numbers in front of the camera, across, down or ahead (axis 0 to 2)
float in_view_along(const View& view, const int16_t* corner, int axis);
// A corner in front of the camera, written straight into `place` so reading it doesn't wait on a returned copy
void in_view(const View& view, const int16_t* corner, Vertex& place);
// The game's places are 16 bits wide, so a place that passes the end comes in at the other
inline float across_the_end(float way)
{
    return way - 65536.0f * std::floor(way / 65536.0f + 0.5f);
}

// The nearest depth an effect is drawn at, and the window it has to start in, which reaches 352 left of the screen and
// 136 above it and is 1024 across
constexpr int kNearestDepth = 48, kWindowLeft = 352, kWindowTop = 136, kWindowSize = 1024;
// The chip's test on whole pixels, with its 16-bit wrap
inline bool on_screen(int x, int y)
{
    return uint16_t(x + kWindowLeft) <= kWindowSize && uint16_t(y + kWindowTop) <= kWindowSize;
}
// The same on a screen word (x in the low half, y in the high half)
inline bool on_screen(uint32_t screen)
{
    return on_screen(int16_t(screen), int16_t(screen >> 16));
}
template <std::floating_point T>
bool on_screen(T x, T y)
{
    return x >= -kWindowLeft && x + kWindowLeft <= kWindowSize && y >= -kWindowTop && y + kWindowTop <= kWindowSize;
}

// How much the chip scales a point's place on the screen at a distance z, h / z. Nearer than half the projection
// distance the division stops at 0x1FFFF (in 16ths of 4096ths), just under 2.
inline float gte_scale(float h, float z)
{
    return 2 * z > h ? h / z : float(0x1FFFF) / 65536.0f;
}
// Where the chip puts a point `view` across or down in front of the camera, before the cut to whole pixels, with its
// limits on the view's place and on the screen's (https://psx-spx.consoledev.net/geometrytransformationenginegte/)
inline float gte_place(float view, float scale, float center)
{
    return std::clamp(std::clamp(view, -32768.0f, 32767.0f) * scale + center, -1024.0f, 1023.0f);
}

inline int whole(float value)
{
    const int truncated = int(value);
    return value < float(truncated) ? truncated - 1 : truncated;
}
void decode_corner(uint32_t word, int shift, int16_t* corner);
uint32_t depth_cue(uint32_t color, const uint8_t* far, int weight);
Shape& new_shape(std::vector<Shape>& shapes, int place, int item, uint32_t length);
// Gives a polygon or line made at the chip's whole pixels its corners' exact places, and a polygon their distances,
// keeping the whole pixels for which triangles the PS1 leaves out
void float_corners(Shape& shape, bool exact, std::span<const GtePoint> corners);
// A piece of a trail between two of its places on the screen, from the lit middle line out to a black corner at each
void add_trail_piece(std::vector<Shape>& shapes, int place, int item, bool exact, bool middle_first,
                     const GtePoint& corner, const GtePoint& middle, uint32_t color, const GtePoint& next_corner,
                     const GtePoint& next_middle, uint32_t next_color);
// A model item's shapes. points holds the corners its parts and the models drawn before it left, which a part reads
// when its polygons or shared corners use corners it didn't write itself.
void make_model(const GameFrame& frame, size_t item, bool exact, bool moving, bool parts_move, PartPoints& points,
                std::vector<Shape>& shapes);
// Fills the frame's shared planes from the game's whole numbers, once the parts' paths are planned
void find_shared_planes(GameFrame& frame);
// Adds the 4 corners in the map of each of a piece's polygons, in the order make_map_item counts them
void piece_corners(const MapDraw& draw, std::vector<std::array<int16_t, 3>>& corners);
// A ground tile's or a map piece's shapes
void make_map_item(const GameFrame& frame, size_t item, bool exact, bool moving, std::vector<Shape>& shapes);
ViewCamera read_view_camera();
bool same_camera(const Camera& camera, const ViewCamera& view);
int packet_role(const GameFrame& frame, const uint8_t* packet);
Vec3 to_vec(const int32_t* v);
void game_turn(const int16_t* turn, float* out);
FrameCamera frame_camera(const ViewCamera& a, const ViewCamera& b, bool cut, float t);
void part_between(const PartPath& path, float progress, float* turn, float* place);
void match_models(GameFrame& now);
// A part that looks the same after a `fraction`th of a turn about one of its own axes, as its animation loops it
struct SpinningPart {
    int joint;
    int fraction;
    Vec3 axis;
};
// A model's spinning parts, from its animations. `data` is the model data the offsets count from.
std::vector<SpinningPart> find_spinning_parts(const uint8_t* data, const uint8_t* end,
                                              const ModelResourceDescriptor& model, const uint32_t* pose_sets,
                                              const uint32_t* animations);
// Found once for each model
const std::vector<SpinningPart>& spinning_parts(const Actor& actor, const uint8_t* model_data);
void finish_frame(GameFrame& now, const GameFrame& before);
void shift_camera(Camera& camera, Vec3 offset);
void shift_view(ViewCamera& camera, Vec3 offset);
void shift_kept(const int32_t* by);
View map_view(const GameFrame& frame, const Item& item, const MapDraw& draw);
View model_view(const ModelParts& model, const Part& part, bool parts_move);
void make_layer(const LayerDraw& d, bool exact, double sx, double sy, double target_y, int item,
                std::vector<Shape>& shapes);
void layer_between(const GameFrame& frame, const LayerDraw& d, double& sx, double& sy, double& target_y);
// The words of a model mesh's header, its counts and scale first, then where its triangles, quads and corners start
// in the model's data, and in MegaMan's meshes where the corners' colors and sharing codes start
enum MeshWord { kMeshCounts, kMeshTriangles, kMeshQuads, kMeshCorners, kMeshColors, kMeshCodes };

// The kinds of the effect queue's items, a world sprite (codes 0x2C to 0x2F), arcs around a world point, arcs at a
// screen place (codes 0xF1 to 0xF7) and a cone (codes 0xF8 to 0xFB)
constexpr uint8_t kEffectSprite = 0x2C, kEffectArcs = 0xF0, kEffectScreenArcs = 0xF4, kEffectCone = 0xF8;
// A code's kind, without the low bits that tell codes of one kind apart
constexpr uint8_t kEffectKindBits = 0xFC;
uint8_t effect_kind(const uint32_t* words);
float around(float a, float b, float t);
EffectState between(const EffectState& a, const EffectState& b, float t);
float sine_at(float step);
float cosine_at(float step);
void gte_point(const View& view, const int16_t* point, int32_t* out);
GtePoint gte_project(const Camera& camera, const int32_t* point);
ScreenPoint gte_screen(const Camera& camera, const float* point);
// ProjectRenderVector's width on the screen of `width` across, at a point in whole units before the map's scale. It is
// 0 for a point farther than `farthest`, nearer than kNearestDepth or far off the screen, and then leaves `depth`
// (distance / 4) as it was.
int render_width(const View& view, const Camera& camera, const int16_t* point, int width, int farthest,
                 GtePoint& at, int16_t* depth);
uint32_t screen_word(int x, int y);
View whole_view(const View& view);
void make_effect(const GameFrame& frame, const EffectDraw& draw, bool exact, bool moving, int item,
                 std::vector<Shape>& shapes);
void make_lock_on(const GameFrame& frame, const LockOnDraw& draw, bool exact, bool moving, int item,
                  std::vector<Shape>& shapes);
void match_effects(GameFrame& now, const GameFrame& before);
const ObjectTurn* turn_of(const GameFrame& frame, const uint8_t* at,
                          const uint8_t* ObjectTurn::*first = &ObjectTurn::first,
                          const uint8_t* ObjectTurn::*end = &ObjectTurn::end);
int average_three(const GteLastPoints& chip);
View object_in_view(const View& view, MATRIX object, const int16_t* place);
// An object turned by its angles as RotMatrixZYX_gte turns it, at `place`
View turned_in_view(const View& view, const int16_t* angles, const int16_t* place);
// The chip's last points for a maker whose corners all go through one view
struct GteProjector : GteLastPoints {
    const View& view;
    const Camera& camera;

    GteProjector(const View& corners_view, const Camera& screen_camera) : view(corners_view), camera(screen_camera) {}

    GtePoint project(const int16_t* point)
    {
        int32_t in_front[3];
        gte_point(view, point, in_front);
        push(gte_project(camera, in_front));
        return points[2];
    }
};
void make_pulsing_item(const GameFrame& frame, const PulsingDraw& draw, bool exact, bool moving, int item,
                       std::vector<Shape>& shapes);
void make_laser_beam_item(const GameFrame& frame, const LaserBeamDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_sera_laser_beam_item(const GameFrame& frame, const SeraLaserBeamDraw& draw, bool exact, bool moving, int item,
                               std::vector<Shape>& shapes);
void make_hit_sparks_item(const GameFrame& frame, const HitSparksDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_ray_burst_item(const GameFrame& frame, const RayBurstDraw& draw, bool exact, bool moving, int item,
                         std::vector<Shape>& shapes);
void make_blast_ring_item(const GameFrame& frame, const BlastRingDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
View frame_view(const GameFrame& frame, const Camera& camera, const uint8_t* first, View view);
void frame_camera_of(const GameFrame& frame, const Camera& camera, const uint8_t* first, bool moving, float* turn,
                       float* place);
int go_between(int from, int to);
uint32_t color_between(uint32_t from, uint32_t to);
void make_teleport_light_item(const GameFrame& frame, const TeleportLightDraw& draw, bool exact, bool moving, int item,
                              std::vector<Shape>& shapes);
void make_ground_shockwave_item(const GameFrame& frame, const GroundShockwaveDraw& draw, bool exact, bool moving,
                                int item, std::vector<Shape>& shapes);
float table_at(const int16_t* table, double angle);
float table_at(float angle, int cosine);
int16_t angle_between(int16_t from, int16_t to);
uint32_t next_seed(uint32_t seed);
void make_drill_spin_item(const GameFrame& frame, const DrillSpinDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_crusher_rings_item(const GameFrame& frame, const CrusherRingsDraw& draw, bool exact, bool moving, int item,
                             std::vector<Shape>& shapes);
void make_spray_item(const GameFrame& frame, const SprayDraw& draw, bool exact, bool moving, int item,
                     std::vector<Shape>& shapes);
void make_world_map_item(const WorldMapDraw& draw, bool exact, bool moving, int item, std::vector<Shape>& shapes);
void make_gradient_item(const GameFrame& frame, const GradientDraw& draw, bool exact, bool moving, int item,
                        std::vector<Shape>& shapes);
void make_storm_band_item(const GameFrame& frame, const StormBandDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_rainbow_item(const GameFrame& frame, const RainbowDraw& draw, bool exact, bool moving, int item,
                       std::vector<Shape>& shapes);
void make_weather_item(const GameFrame& frame, const WeatherDraw& draw, bool exact, bool moving, int item,
                       std::vector<Shape>& shapes);
void make_snowstorm_item(const GameFrame& frame, const SnowstormDraw& draw, bool exact, bool moving, int item,
                         std::vector<Shape>& shapes);
void make_spinning_wipe_item(const SpinningWipeDraw& draw, bool exact, bool moving, int item,
                             std::vector<Shape>& shapes);
void make_ripple_item(const RippleDraw& draw, bool exact, bool moving, int item, std::vector<Shape>& shapes);
void make_shadow_item(const GameFrame& frame, const ShadowDraw& draw, bool exact, bool moving, int item,
                      std::vector<Shape>& shapes);
// Makes room for where each shadow made for the frame lies (shadow_columns), with none made yet
void start_made_shadows(size_t shadows);
void match_shadows(GameFrame& now, const GameFrame& before);
void shift_kept_shadows(const int32_t* by);
ScreenPoint perspective(const Vertex& point, const Camera& camera, float& depth, bool whole);
// The distance perspective() gives a point, 0 behind the camera
inline float perspective_depth(float z, const Camera& camera)
{
    return z < float(camera.near_z) && z <= 0 ? 0 : z;
}
void make_black_hole_item(const GameFrame& frame, const BlackHoleDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_tongue_item(const GameFrame& frame, const TongueDraw& draw, bool exact, bool moving, int item,
                      std::vector<Shape>& shapes);
void make_scrolling_background_item(const ScrollingBackgroundDraw& draw, bool exact, bool moving, int item,
                                    std::vector<Shape>& shapes);
void make_ribbon_trail_item(const GameFrame& frame, const RibbonTrailDraw& draw, bool exact, bool moving, int item,
                            std::vector<Shape>& shapes);
void make_charge_arcs_item(const GameFrame& frame, const ChargeArcsDraw& draw, bool exact, bool moving, int item,
                           std::vector<Shape>& shapes);
void make_blade_arm_beam_item(const GameFrame& frame, const BladeArmBeamDraw& draw, bool exact, bool moving, int item,
                              std::vector<Shape>& shapes);
void make_shield_item(const GameFrame& frame, const ShieldDraw& draw, bool exact, bool moving, int item,
                      std::vector<Shape>& shapes);
void make_star_flash_item(const GameFrame& frame, const StarFlashDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_glow_trail_item(const GameFrame& frame, const GlowTrailDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes);
void make_ring_column_item(const GameFrame& frame, const RingColumnDraw& draw, bool exact, bool moving, int item,
                           std::vector<Shape>& shapes);
void make_trail_item(const GameFrame& frame, const TrailDraw& draw, bool exact, bool moving, int item,
                     std::vector<Shape>& shapes);
void match_turns(GameFrame& now, const GameFrame& before);
void match_newest(GameFrame& now, const GameFrame& before);
Vec3 into_world(const ViewCamera& camera, Vec3 point);
Vec3 out_of_world(const ViewCamera& camera, Vec3 point);
Vec3 in_front_of(const ViewCamera& camera, const StoredPoint& point);
void pair_points(GameFrame& now, const GameFrame& before);
void find_starts(GameFrame& now, const GameFrame& before);
const ObjectTurn* writer_of(const GameFrame& frame, const void* packet);
void match_laser_starts(GameFrame& now, const GameFrame& before);
void match_pulsings(GameFrame& now, const GameFrame& before);
void effect_packets(const GameFrame& frame, const EffectDraw& draw, std::vector<const uint32_t*>& packets);
// False when it doesn't go between frames. A limited move is that of the place the chip gives the point, held to its
// range.
bool point_path(const GameFrame& frame, size_t found, float& dx, float& dy, float& depth, bool limited);
size_t effect_item_words(uint8_t kind);
Item& add_item(GameFrame& frame, ItemKind kind, size_t list_index, const void* owner, const uint8_t* first,
               const uint8_t* end, int fog_step, bool made_here);

template <typename Draw>
void match_by_owner(std::vector<Draw>& now, const std::vector<Draw>& before)
{
    for (Draw& draw : now) {
        for (size_t i = 0; draw.owner && i < before.size(); ++i) {
            if (before[i].owner == draw.owner && before[i].generation == draw.generation) {
                draw.before = int(i);
                break;
            }
        }
    }
}

// The chip's points it works out are left out of its object's own until it ends
template <typename Draw>
Draw& begin_draw(std::vector<Draw>& list, const void* owner)
{
    Draw& draw = list.emplace_back();
    draw.camera = current_camera();
    draw.first = next_packet();
    draw.owner = owner;
    draw.generation = generation_of(owner);
    g_game_frames[g_building].points_skipped = true;
    return draw;
}

template <typename Draw>
Draw* drawing(std::vector<Draw>& list)
{
    return list.empty() || list.back().end ? nullptr : &list.back();
}

template <typename Draw>
void end_draw(std::vector<Draw>& list, ItemKind kind, const void* end = nullptr)
{
    GameFrame& frame = g_game_frames[g_building];
    frame.points_skipped = false;
    if (Draw* draw = drawing(list)) {
        draw->end = end ? static_cast<const uint8_t*>(end) : next_packet();
        add_item(frame, kind, list.size() - 1, nullptr, draw->first, draw->end, -1, true);
    }
}

}  // namespace frame_interpolation
