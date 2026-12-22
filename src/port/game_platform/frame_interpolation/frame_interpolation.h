#pragma once
// The game's 3D kept as what it draws each game frame, so shapes can be made again for a frame's own camera and poses.
#include "renderer/drawing_list.h"

#include <cstdint>
#include <string>
#include <vector>

namespace frame_interpolation {

enum class ItemKind {
    kModel,
    kTile,
    kPiece,
    kLayer,
    kEffect,
    kLockOn,
    kPulsing,
    kLaserBeam,
    kSeraLaserBeam,
    kHitSparks,
    kTrail,
    kRayBurst,
    kBlastRing,
    kBlackHole,
    kTeleportLight,
    kGroundShockwave,
    kDrillSpin,
    kCrusherRings,
    kSpray,
    kWorldMap,
    kGradient,
    kStormBand,
    kRainbow,
    kWeather,
    kSnowstorm,
    kSpinningWipe,
    kShadow,
    kTongue,
    kScrollingBackground,
    kRibbonTrail,
    kChargeArcs,
    kBladeArmBeam,
    kShield,
    kStarFlash,
    kGlowTrail,
    kRingColumn,
    kRipple
};

enum class DepthRule : uint8_t {
    kTrueDepth,
    kByGameOrder,  // over what the game draws before it
    kOnFloor,      // never lower than just above the floor it stands on
};

// A model, ground tile, map piece, sky layer, effect queue item or effect remade on its own (from kLockOn on) that the
// game drew. The owner is a model's or a sky layer's; fog_step is -1 for a model without fog.
struct Item {
    const void* owner;
    const uint8_t* first;
    const uint8_t* end;
    int fog_step;
    bool made_here;
    ItemKind kind;
    DepthRule depth_rule = DepthRule::kTrueDepth;
};

struct TextureCoordinates {
    float u, v;
};

// place is in the 3D ordering table, item is the frame's item it belongs to
struct Shape {
    int place = 0;
    int item = 0;
    uint8_t decal = 0;     // how far behind another surface a decal still shows
    // For each of its two triangles, the plane it shares with others of its model or map piece (0 for none)
    uint16_t shared_plane[2] = {};
    int8_t fog_step = -1;  // -1 without fog
    bool map_fog = false;  // the map's, whose palettes have all 8 faded copies
    // The corners lie at x and y with their distances (0 for none) instead of the packet's whole pixels
    bool floats = false;
    bool exact_texture = false;  // the texture's places are in texture instead of the packet's whole texels
    uint32_t source = 0;         // the game's polygon it is made from, counted from 1 within its item; 0 for none
    // With float corners, the triangles the PS1 leaves out by the chip's whole pixels (TrianglesLeftOut), or -1 to
    // take them from the float corners
    int8_t left_out = -1;
    bool cut_further = false;  // a piece of a map polygon the PS1's chip refuses, cut further than the game cuts
    uint32_t length = 0;         // the packet's words after the first
    uint32_t packet[13] = {};  // the first word gives the length (its link is unused), then the shape's words
    float x[4] = {}, y[4] = {}, distance[4] = {};
    TextureCoordinates texture[4] = {};
};

// How many times the game gave an object's place in its lists out or put the object somewhere at once
// (FIObjectCreated, FIObjectPlaced)
uint32_t generation_of(const void* object);
// Whether a walk-through exit has moved MegaMan and everything else in the frame the game is building (FIAreaShift)
bool area_shifted();
// Called from game_display's BeginFrameDraws. The frame the game built becomes the frame drawn.
void begin_frame_draws();
const std::vector<Item>& items();
// -1 for none. An effect's sprite is its own item in the effect queue.
int item_of(const void* packet);
// progress goes from the frame before (0) to the frame drawn (1)
void start_frame(float progress);
// The shadow's packet and its place in the game's queue, from DrawShadows, with no packet for one it skips for its
// height
void note_shadow(const void* packet, const void* queued, const void* caster);
const void* shadow_caster(int item);
bool shadow_too_high(int item);
// The box in the 3D that each shadow of the frame drawn falls through, with who casts it, in the frame's order. One
// that can't be drawn onto surfaces has no caster.
void shadow_columns(std::vector<renderer::Surface>& columns, std::vector<const void*>& casters);
// A drawn shadow's number among them; -1 for an item that isn't one, or when its column wasn't placed from a shape
// made for the frame as `made` says
int shadow_column(int item, bool made);
// With exact, the game's whole-number arithmetic gives the game's own shapes; otherwise they are made in floats
void make_shapes(bool exact, std::vector<Shape>& shapes);

// How one of the game's own 3D points moves in the frame, brought back in front of its camera, moved with that
// camera and put on the screen again.
struct PointMove {
    float turn[9], place[3];
    float h, center_x, center_y;
    // False when the point would end up behind the camera; it then stays where it is
    bool apply(float& x, float& y, float& depth) const;
};
// Null when the packet's points stay. A shadow follows its caster along the ground.
const PointMove* point_move(const void* packet, int item, const void* follows);

// Keeps where a point the game stored as whole pixels really lies, and gives its number in the frame, -1 if not kept
int32_t note_stored_point(const void* stored, uint32_t position, float x, float y, float distance);
// Where a corner of the game's own 3D shapes goes in the frame, along its point's path from the game frame before
bool corner_path(int32_t point, float& dx, float& dy, float& depth);
// How far a whole-pixel corner of a packet moves with its point. False for a point of -1.
bool corner_move(const void* packet, int32_t point, float& dx, float& dy);
// In a frame between game frames (`between`), what the game changes in video memory from one game frame to the next,
// as texture strips it scrolls by copies and palette rows that change by a few steps.
struct FrameTextures {
    int strips = 0, palette_rows = 0;
};
FrameTextures add_frame_textures(float progress, bool between, renderer::List& list);
// Gives shapes made for a frame the places the game gave their polygons in the game frame drawn's 3D ordering table, so
// they keep their order against the game's packets.
void take_game_places(std::vector<Shape>& shapes);
// Finds those places with the game's arithmetic, once a game frame, before the frame's shapes are made, so the shadows'
// boxes stay the frame's
void make_game_places();
// How far the camera has turned, in radians, and moved, in the map's units, since the game frame drawn. Both are 0
// when the frames between won't follow it there.
struct CameraChange {
    float turn = 0, move = 0;
};
CameraChange camera_change_being_built();
// The lock-on's ring and the round glows with 4 times as many steps around as the game's
void set_round_rings(bool round);
// Looks each frame for triangles of one model or map piece that lie in one plane over each other, for the depth test
void set_shared_planes(bool on);
// The map's data was loaded anew, so what is kept of its pieces' planes no longer holds
void map_data_loaded();
// The same for what is kept of the models' animations
void model_data_loaded();
bool round_rings();

// For the debug window
struct FrameStats {
    float progress = 1;
    bool camera_moves[2] = {};
    bool cut = false;
    int models = 0, paired = 0, parts = 0, moving_parts = 0;
    int effects = 0, paired_effects = 0;
};
const FrameStats& frame_stats();
std::string compare_with_game();

// Whether the camera cut between the game frame before and the game frame drawn, so no frames go between them, for
// the drawing report
bool frame_cut();
// And whether a walk-through exit moved everything by the game's offset, which the frame before was moved by too
bool frame_carried();

// Who drew an item and whether it goes between frames, for the drawing report (empty for the map and the sky)
std::string describe_item(int item);
// Whose turn wrote a packet and how that object moved, for the drawing report. Packets with the same writer_key share
// a description.
std::string describe_writer(const void* packet);
const void* writer_key(const void* packet);
// The update functions the descriptions gave by their addresses since the last call, and names for such addresses
void take_described(std::vector<uintptr_t>& into);
std::string name_functions(const std::vector<uintptr_t>& addresses);

}  // namespace frame_interpolation
