#include "game_platform/frame_interpolation/internal.h"

#include <cassert>

namespace frame_interpolation {

// The game frame being built, the game frame the frames show, and the one before it, which they move from
GameFrame g_game_frames[3];

int g_building = 0, g_drawn = 1, g_before = 2;

// How many times each place in the game's lists of objects was given out
std::unordered_map<const void*, uint32_t> g_generations;

uint32_t generation_of(const void* object)
{
    const auto found = g_generations.find(object);
    return found != g_generations.end() ? found->second : 0u;
}

bool area_shifted()
{
    return g_game_frames[g_building].shifted;
}

const uint8_t* next_packet()
{
    return reinterpret_cast<const uint8_t*>(g_nextPacket);
}

const uint8_t* effect_queue_end()
{
    return reinterpret_cast<const uint8_t*>(g_nextEffectPacket);
}

const uint8_t* pulsing_shapes_end()
{
    return reinterpret_cast<const uint8_t*>(g_pulsingShapesEnd);
}

Camera current_camera()
{
    Camera camera;
    std::memcpy(camera.turn, g_viewMatrix.rotation, sizeof(camera.turn));
    std::memcpy(camera.place, g_viewMatrix.translation, sizeof(camera.place));
    camera.h = g_geometry.h;
    camera.center_x = g_geometry.ofx >> 16;
    camera.center_y = g_geometry.ofy >> 16;
    // Nearer than half of H the PS1's projection divide saturates, so points there keep that distance's size
    camera.near_z = g_geometry.h / 2;
    // The far color registers hold each channel with 4 bits of fraction
    camera.far_color[0] = uint8_t(g_geometry.fc[0] >> 4);
    camera.far_color[1] = uint8_t(g_geometry.fc[1] >> 4);
    camera.far_color[2] = uint8_t(g_geometry.fc[2] >> 4);
    camera.map_scale_shift = g_mapScaleShift;
    return camera;
}

MapDraw current_map_draw(int kind)
{
    MapDraw draw{};
    draw.kind = kind;
    std::memcpy(draw.turn, g_geometry.rt, sizeof(draw.turn));
    std::memcpy(draw.place, g_geometry.tr, sizeof(draw.place));
    draw.h = g_geometry.h;
    draw.center_x = g_geometry.ofx >> 16;
    draw.center_y = g_geometry.ofy >> 16;
    draw.far_color[0] = uint8_t(g_geometry.fc[0] >> 4);
    draw.far_color[1] = uint8_t(g_geometry.fc[1] >> 4);
    draw.far_color[2] = uint8_t(g_geometry.fc[2] >> 4);
    draw.map_scale_shift = g_mapScaleShift;
    draw.near_distance = g_nearDrawDistance;
    draw.light_distance = g_lightPatternDistance;
    draw.light_scroll_x = g_lightPatternScrollX;
    draw.light_scroll_z = g_lightPatternScrollZ;
    draw.frame_counter = int16_t(g_frameCounter);
    draw.color_hook = g_mapTileColorAdjust == &UpdateSaulKadaRuinsSceneColors;
    return draw;
}

float g_progress = 1;

FrameCamera g_frames[2];

FrameStats g_stats;

uint32_t g_frames_begun = 0;

// Sorted, for finding an item by a packet
void find_ranges(GameFrame& frame)
{
    frame.ranges.clear();
    for (size_t i = 0; i < frame.items.size(); ++i) {
        const Item& item = frame.items[i];
        if (item.end > item.first) {
            frame.ranges.push_back({item.first, item.end, int(i)});
        }
        if (item.kind == ItemKind::kEffect) {
            const EffectDraw& draw = frame.effects[frame.list_indexes[i]];
            const uint8_t kind = effect_kind(frame.effect_words.data() + draw.words);
            if (kind == kEffectSprite || kind == kEffectArcs || kind == kEffectScreenArcs) {
                const auto* at = reinterpret_cast<const uint8_t*>(draw.address);
                frame.ranges.push_back({at, at + 4 * effect_item_words(kind), int(i)});
            }
        }
    }
    std::sort(frame.ranges.begin(), frame.ranges.end(),
              [](const Range& a, const Range& b) { return a.first < b.first; });
}

Item& add_item(GameFrame& frame, ItemKind kind, size_t list_index, const void* owner, const uint8_t* first,
               const uint8_t* end, int fog_step, bool made_here)
{
    frame.list_indexes.push_back(list_index);
    return frame.items.emplace_back(Item{owner, first, std::max(first, end), fog_step, made_here, kind});
}

// The game frame before, moved by a walk-through exit's offset so the frames go on across it. Only where the map's
// scale is 1, since the models, effects and map share their units there.
void rebase(GameFrame& frame, const int32_t* by)
{
    const Vec3 offset{float(by[0]), float(by[1]), float(by[2])};
    auto move_place = [by](int16_t* place) {
        for (int i = 0; i < 3; ++i) {
            place[i] = int16_t(place[i] + by[i]);
        }
    };
    // x and z in the low halves of two words, the way the effect queue and the pickups' list keep a place
    auto move_words = [by](uint32_t* words, int x, int z) {
        words[x] = (words[x] & 0xFFFF0000u) | uint16_t(int16_t(words[x]) + by[0]);
        words[z] = (words[z] & 0xFFFF0000u) | uint16_t(int16_t(words[z]) + by[2]);
    };
    auto cameras = [&offset](auto& draws) {
        for (auto& draw : draws) {
            shift_camera(draw.camera, offset);
        }
    };
    shift_view(frame.cameras[0], offset);
    shift_view(frame.cameras[1], offset);
    shift_view(frame.made, offset);
    cameras(frame.model_parts);
    for (Part& part : frame.parts) {
        move_place(part.place);
    }
    for (ObjectTurn& turn : frame.turns) {
        for (int i = 0; i < 3; ++i) {
            turn.place[i] += float(by[i]);
        }
    }
    cameras(frame.effect_passes);
    for (const EffectDraw& draw : frame.effects) {
        uint32_t* words = frame.effect_words.data() + draw.words;
        const uint8_t kind = effect_kind(words);
        if (kind == kEffectSprite || kind == kEffectArcs || kind == kEffectCone) {
            move_words(words, 2, 4);
        }
    }
    cameras(frame.lock_ons);
    for (LockOnDraw& draw : frame.lock_ons) {
        move_place(draw.point);
    }
    cameras(frame.pulsing_passes);
    for (const PulsingDraw& draw : frame.pulsings) {
        move_words(frame.pulsing_words.data() + draw.words, 1, 2);
    }
    cameras(frame.laser_beams);
    for (LaserBeamDraw& draw : frame.laser_beams) {
        move_place(draw.place);
    }
    cameras(frame.sera_laser_beams);
    for (SeraLaserBeamDraw& draw : frame.sera_laser_beams) {
        move_place(draw.place);
    }
    cameras(frame.hit_sparks);
    for (SparkRay& ray : frame.spark_rays) {
        move_place(ray.start);
        move_place(ray.end);
    }
    cameras(frame.trails);
    for (TrailPoint& point : frame.trail_points) {
        move_place(point.place);
    }
    cameras(frame.ray_bursts);
    for (RayBurstDraw& draw : frame.ray_bursts) {
        move_place(draw.place);
    }
    cameras(frame.blast_rings);
    for (BlastRingDraw& draw : frame.blast_rings) {
        move_place(draw.place);
    }
    cameras(frame.black_holes);
    for (BlackHoleDraw& draw : frame.black_holes) {
        move_place(draw.place);
    }
    cameras(frame.teleport_lights);
    for (TeleportLightDraw& draw : frame.teleport_lights) {
        move_place(draw.place);
    }
    cameras(frame.ground_shockwaves);
    for (GroundShockwaveDraw& draw : frame.ground_shockwaves) {
        move_place(draw.place);
    }
    cameras(frame.drill_spins);
    for (DrillSpinDraw& draw : frame.drill_spins) {
        move_place(draw.hand);
    }
    cameras(frame.crusher_rings);
    for (CrusherRingsDraw& draw : frame.crusher_rings) {
        move_place(draw.place);
    }
    cameras(frame.sprays);
    for (SprayStreak& streak : frame.spray_streaks) {
        move_place(streak.from);
        move_place(streak.to);
    }
    cameras(frame.rainbows);
    for (RainbowDraw& draw : frame.rainbows) {
        for (int i = 0; i < 3; ++i) {
            draw.place[i] += by[i];
        }
    }
    cameras(frame.shadows);
    for (ShadowDraw& draw : frame.shadows) {
        move_place(draw.place);
    }
    cameras(frame.tongues);
    for (TongueDraw& draw : frame.tongues) {
        move_place(draw.place);
    }
    cameras(frame.charge_arcs);
    for (ChargeArcsDraw& draw : frame.charge_arcs) {
        move_place(draw.place);
    }
    cameras(frame.blade_arm_beams);
    for (BladeArmBeamDraw& draw : frame.blade_arm_beams) {
        for (int16_t* place : draw.places) {
            move_place(place);
        }
    }
    cameras(frame.shields);
    for (ShieldDraw& draw : frame.shields) {
        move_place(draw.center);
    }
    cameras(frame.star_flashes);
    for (StarFlashDraw& draw : frame.star_flashes) {
        move_place(draw.place);
    }
    cameras(frame.glow_trails);
    for (GlowTrailDraw& draw : frame.glow_trails) {
        move_place(draw.place);
    }
    cameras(frame.ribbon_trails);
    for (std::array<int16_t, 3>& point : frame.ribbon_points) {
        move_place(point.data());
    }
    cameras(frame.ring_columns);
    cameras(frame.world_maps);
    cameras(frame.gradients);
    cameras(frame.storm_bands);
    cameras(frame.weathers);
    cameras(frame.snowstorms);
    cameras(frame.spinning_wipes);
    cameras(frame.ripples);
    cameras(frame.scrolling_backgrounds);
}

void begin_frame_draws()
{
    GameFrame& now = g_game_frames[g_building];
    if (now.shifted) {
        if (g_game_frames[g_drawn].cameras[1].map_scale_shift == 0 && read_view_camera().map_scale_shift == 0) {
            rebase(g_game_frames[g_drawn], now.shift);
            shift_kept(now.shift);
            shift_kept_shadows(now.shift);
        } else {
            now.shifted = false;
        }
    }
    finish_frame(now, g_game_frames[g_drawn]);
    find_ranges(now);
    match_models(now);
    find_shared_planes(now);
    match_effects(now, g_game_frames[g_drawn]);
    match_pulsings(now, g_game_frames[g_drawn]);
    match_by_owner(now.laser_beams, g_game_frames[g_drawn].laser_beams);
    match_by_owner(now.sera_laser_beams, g_game_frames[g_drawn].sera_laser_beams);
    match_by_owner(now.hit_sparks, g_game_frames[g_drawn].hit_sparks);
    match_by_owner(now.trails, g_game_frames[g_drawn].trails);
    match_by_owner(now.ray_bursts, g_game_frames[g_drawn].ray_bursts);
    match_by_owner(now.blast_rings, g_game_frames[g_drawn].blast_rings);
    match_by_owner(now.black_holes, g_game_frames[g_drawn].black_holes);
    match_by_owner(now.teleport_lights, g_game_frames[g_drawn].teleport_lights);
    match_by_owner(now.ground_shockwaves, g_game_frames[g_drawn].ground_shockwaves);
    match_by_owner(now.drill_spins, g_game_frames[g_drawn].drill_spins);
    match_by_owner(now.crusher_rings, g_game_frames[g_drawn].crusher_rings);
    match_by_owner(now.sprays, g_game_frames[g_drawn].sprays);
    match_by_owner(now.world_maps, g_game_frames[g_drawn].world_maps);
    match_by_owner(now.gradients, g_game_frames[g_drawn].gradients);
    match_by_owner(now.storm_bands, g_game_frames[g_drawn].storm_bands);
    match_by_owner(now.rainbows, g_game_frames[g_drawn].rainbows);
    match_by_owner(now.weathers, g_game_frames[g_drawn].weathers);
    match_by_owner(now.snowstorms, g_game_frames[g_drawn].snowstorms);
    match_by_owner(now.spinning_wipes, g_game_frames[g_drawn].spinning_wipes);
    match_by_owner(now.ripples, g_game_frames[g_drawn].ripples);
    match_shadows(now, g_game_frames[g_drawn]);
    match_by_owner(now.tongues, g_game_frames[g_drawn].tongues);
    match_by_owner(now.scrolling_backgrounds, g_game_frames[g_drawn].scrolling_backgrounds);
    match_by_owner(now.ribbon_trails, g_game_frames[g_drawn].ribbon_trails);
    match_by_owner(now.charge_arcs, g_game_frames[g_drawn].charge_arcs);
    match_by_owner(now.blade_arm_beams, g_game_frames[g_drawn].blade_arm_beams);
    match_by_owner(now.shields, g_game_frames[g_drawn].shields);
    match_by_owner(now.star_flashes, g_game_frames[g_drawn].star_flashes);
    match_by_owner(now.glow_trails, g_game_frames[g_drawn].glow_trails);
    match_by_owner(now.ring_columns, g_game_frames[g_drawn].ring_columns);
    match_turns(now, g_game_frames[g_drawn]);
    match_laser_starts(now, g_game_frames[g_drawn]);
    match_newest(now, g_game_frames[g_drawn]);
    pair_points(now, g_game_frames[g_drawn]);
    find_starts(now, g_game_frames[g_drawn]);
    const int reused = g_before;
    g_before = g_drawn;
    g_drawn = g_building;
    g_building = reused;
    g_game_frames[g_building].clear();
    ++g_frames_begun;
}

bool frame_cut()
{
    return g_game_frames[g_drawn].cut[1];
}

bool frame_carried()
{
    return g_game_frames[g_drawn].shifted;
}

const std::vector<Item>& items()
{
    return g_game_frames[g_drawn].items;
}

namespace {

int look_up_item(const void* packet)
{
    const std::vector<Range>& ranges = g_game_frames[g_drawn].ranges;
    const Range* const first = ranges.data();
    const size_t count = ranges.size();
    const auto* at = static_cast<const uint8_t*>(packet);
    // Asked for mostly in runs of one item's packets
    static size_t last = 0;
    if (last < count && at >= first[last].first && at < first[last].end &&
        (last + 1 == count || at < first[last + 1].first)) {
        return first[last].item;
    }
    const Range* next = std::upper_bound(first, first + count, at,
                                         [](const uint8_t* p, const Range& range) { return p < range.first; });
    if (next == first || at >= (next - 1)->end) {
        return -1;
    }
    last = size_t(next - 1 - first);
    return (next - 1)->item;
}

}  // namespace

int item_of(const void* packet)
{
    // Often asked for several times in a row for one packet
    static const void* asked = nullptr;
    static uint32_t asked_in = 0;
    static int answer = -1;
    if (packet != asked || asked_in != g_frames_begun) {
        answer = look_up_item(packet);
        asked = packet;
        asked_in = g_frames_begun;
    }
    return answer;
}

void start_frame(float progress)
{
    const GameFrame& before = g_game_frames[g_before];
    const GameFrame& drawn = g_game_frames[g_drawn];
    g_progress = std::clamp(progress, 0.0f, 1.0f);
    start_made_shadows(0);
    for (int role = 0; role < 2; ++role) {
        g_frames[role] = frame_camera(before.cameras[role], drawn.cameras[role], drawn.cut[role], g_progress);
    }
    g_stats = FrameStats{};
    g_stats.progress = g_progress;
    g_stats.camera_moves[0] = g_frames[0].moves;
    g_stats.camera_moves[1] = g_frames[1].moves;
    g_stats.cut = drawn.cut[1];
    for (const ModelParts& model : drawn.model_parts) {
        ++g_stats.models;
        g_stats.paired += model.paired ? 1 : 0;
        g_stats.parts += int(model.part_count);
        for (size_t p = model.first_part; model.paired && p < model.first_part + model.part_count; ++p) {
            g_stats.moving_parts += drawn.parts[p].path.moves ? 1 : 0;
        }
    }
    for (const EffectDraw& draw : drawn.effects) {
        ++g_stats.effects;
        g_stats.paired_effects += draw.before >= 0 ? 1 : 0;
    }
}

const FrameStats& frame_stats()
{
    return g_stats;
}

namespace {

void make_item(const GameFrame& frame, size_t i, bool exact, bool moving, bool parts_move, PartPoints& points,
               std::vector<Shape>& shapes)
{
    const Item& item = frame.items[i];
    const size_t list_index = frame.list_indexes[i];
    const int at = int(i);
    switch (item.kind) {
    case ItemKind::kModel:
        make_model(frame, i, exact, moving, parts_move, points, shapes);
        break;
    case ItemKind::kTile:
    case ItemKind::kPiece:
        make_map_item(frame, i, exact, moving, shapes);
        break;
    case ItemKind::kLayer: {
        const LayerDraw& d = frame.layers[list_index];
        double sx = double(int16_t(d.x >> 16)), sy = double(int16_t(d.y >> 16)), target_y = d.camera_target_y;
        if (!exact) {
            layer_between(frame, d, sx, sy, target_y);
        }
        make_layer(d, exact, sx, sy, target_y, at, shapes);
        break;
    }
    case ItemKind::kEffect:
        make_effect(frame, frame.effects[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kLockOn:
        make_lock_on(frame, frame.lock_ons[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kPulsing:
        make_pulsing_item(frame, frame.pulsings[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kLaserBeam:
        make_laser_beam_item(frame, frame.laser_beams[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kSeraLaserBeam:
        make_sera_laser_beam_item(frame, frame.sera_laser_beams[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kHitSparks:
        make_hit_sparks_item(frame, frame.hit_sparks[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kTrail:
        make_trail_item(frame, frame.trails[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kRayBurst:
        make_ray_burst_item(frame, frame.ray_bursts[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kBlastRing:
        make_blast_ring_item(frame, frame.blast_rings[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kBlackHole:
        make_black_hole_item(frame, frame.black_holes[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kTeleportLight:
        make_teleport_light_item(frame, frame.teleport_lights[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kGroundShockwave:
        make_ground_shockwave_item(frame, frame.ground_shockwaves[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kDrillSpin:
        make_drill_spin_item(frame, frame.drill_spins[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kCrusherRings:
        make_crusher_rings_item(frame, frame.crusher_rings[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kSpray:
        make_spray_item(frame, frame.sprays[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kWorldMap:
        make_world_map_item(frame.world_maps[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kGradient:
        make_gradient_item(frame, frame.gradients[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kStormBand:
        make_storm_band_item(frame, frame.storm_bands[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kRainbow:
        make_rainbow_item(frame, frame.rainbows[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kWeather:
        make_weather_item(frame, frame.weathers[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kSnowstorm:
        make_snowstorm_item(frame, frame.snowstorms[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kSpinningWipe:
        make_spinning_wipe_item(frame.spinning_wipes[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kRipple:
        make_ripple_item(frame.ripples[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kShadow:
        make_shadow_item(frame, frame.shadows[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kTongue:
        make_tongue_item(frame, frame.tongues[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kScrollingBackground:
        make_scrolling_background_item(frame.scrolling_backgrounds[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kRibbonTrail:
        make_ribbon_trail_item(frame, frame.ribbon_trails[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kChargeArcs:
        make_charge_arcs_item(frame, frame.charge_arcs[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kBladeArmBeam:
        make_blade_arm_beam_item(frame, frame.blade_arm_beams[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kShield:
        make_shield_item(frame, frame.shields[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kGlowTrail:
        make_glow_trail_item(frame, frame.glow_trails[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kRingColumn:
        make_ring_column_item(frame, frame.ring_columns[list_index], exact, moving, at, shapes);
        break;
    case ItemKind::kStarFlash:
        make_star_flash_item(frame, frame.star_flashes[list_index], exact, moving, at, shapes);
        break;
    }
}

// The kinds whose shapes say which of the game's polygons they are made from
bool numbers_polygons(ItemKind kind)
{
    return kind == ItemKind::kModel || kind == ItemKind::kTile || kind == ItemKind::kPiece ||
           kind == ItemKind::kChargeArcs;
}

// With numbered_only, only the items whose shapes take the game's places
void make_items(bool exact, bool numbered_only, std::vector<Shape>& shapes)
{
    const GameFrame& frame = g_game_frames[g_drawn];
    const bool moving = !exact && g_progress < 1;
    const bool parts_move = moving && !frame.cut[1];
    // The models' list of corners starts empty, where the game's keeps what the frame before left, which only a model
    // reading a shared corner it never wrote would see
    static PartPoints points;
    points = {};
    start_made_shadows(frame.shadows.size());
    // A model drawn elsewhere than the 3D ordering table is made too. Its mesh parts leave no shapes, but MegaMan's do.
    for (size_t i = 0; i < frame.items.size(); ++i) {
        const ItemKind kind = frame.items[i].kind;
        if ((kind == ItemKind::kModel || frame.items[i].made_here) && (!numbered_only || numbers_polygons(kind))) {
            make_item(frame, i, exact, moving, parts_move, points, shapes);
        }
    }
}

}  // namespace

void make_shapes(bool exact, std::vector<Shape>& shapes)
{
    make_items(exact, false, shapes);
}

namespace {

// The places the game gave the frame drawn's polygons. g_game_first holds where each item's polygons start in
// g_game_places, -1 for a polygon the game drew nothing of.
std::vector<uint32_t> g_game_first;
std::vector<int> g_game_places;

}  // namespace

void make_game_places()
{
    static std::vector<Shape> game;
    static uint32_t made_for = ~0u;
    if (made_for == g_frames_begun) {
        return;
    }
    made_for = g_frames_begun;
    game.clear();
    make_items(true, true, game);
    const size_t items = g_game_frames[g_drawn].items.size();
    g_game_first.assign(items + 1, 0);
    for (const Shape& shape : game) {
        g_game_first[size_t(shape.item) + 1] = std::max(g_game_first[size_t(shape.item) + 1], shape.source);
    }
    for (size_t i = 0; i < items; ++i) {
        g_game_first[i + 1] += g_game_first[i];
    }
    g_game_places.assign(g_game_first[items], -1);
    for (const Shape& shape : game) {
        if (shape.source > 0) {
            g_game_places[g_game_first[size_t(shape.item)] + shape.source - 1] = shape.place;
        }
    }
}

void take_game_places(std::vector<Shape>& shapes)
{
    for (Shape& shape : shapes) {
        const size_t item = size_t(shape.item);
        if (shape.source == 0 || item + 1 >= g_game_first.size()) {
            continue;
        }
        assert(numbers_polygons(g_game_frames[g_drawn].items[item].kind));
        const uint32_t at = g_game_first[item] + shape.source - 1;
        if (at < g_game_first[item + 1] && g_game_places[at] >= 0) {
            shape.place = g_game_places[at];
        }
    }
}

void set_round_rings(bool round)
{
    g_round_rings = round;
}

bool round_rings()
{
    return g_round_rings;
}

}  // namespace frame_interpolation

extern "C" {

void FIObjectCreated(const void* object)
{
    ++frame_interpolation::g_generations[object];
    SoundObjectCreated(object);
}

void FIObjectPlaced(const void* object)
{
    ++frame_interpolation::g_generations[object];
    // The gameplay camera follows MegaMan, and a scene's can follow him or one of its actors
    const SceneCamera& scene = g_sceneCamera;
    const void* followed = nullptr;
    if (g_cameraState.modeData.bytes.mode == 0 || (g_cameraState.modeData.bytes.mode == 1 && scene.follow == 2)) {
        followed = &g_player;
    } else if (g_cameraState.modeData.bytes.mode == 1 && scene.follow == 1) {
        followed = g_eventScene.entitiesData.entities[scene.followEntity];
    }
    if (object == followed) {
        FICameraCut();
    }
}

void FIObjectCarried(const void* object, const void* carrier)
{
    using namespace frame_interpolation;
    // Each carried object's carrier and its generation when last carried
    static std::unordered_map<const void*, std::pair<const void*, uint32_t>> carried;
    const std::pair<const void*, uint32_t> now{carrier, g_generations[carrier]};
    const auto found = carried.find(object);
    if (found != carried.end() && found->second.first == carrier && found->second.second != now.second) {
        FIObjectPlaced(object);
    }
    carried[object] = now;
}

void FIObjectOnFloor(const void* object, int height)
{
    // FindFloorHeightAt's answer where it finds no floor
    constexpr int16_t kNoFloor = 0x7fff;
    static std::unordered_map<const void*, bool> without_floor;
    const bool none = int16_t(height) == kNoFloor;
    const auto [found, added] = without_floor.try_emplace(object, none);
    if (!added && found->second != none) {
        FIObjectPlaced(object);
    }
    found->second = none;
}

void FIFrameArea(unsigned area)
{
    frame_interpolation::GameFrame& frame = frame_interpolation::g_game_frames[frame_interpolation::g_building];
    frame.area = area;
    frame.area_known = true;
}

void FIAreaShift(int x, int z)
{
    frame_interpolation::GameFrame& frame = frame_interpolation::g_game_frames[frame_interpolation::g_building];
    frame.shifted = true;
    frame.shift[0] = x;
    frame.shift[1] = 0;
    frame.shift[2] = z;
}

void FIFrameStart(const void* packets)
{
    frame_interpolation::g_game_frames[frame_interpolation::g_building].packets_start =
        static_cast<const uint8_t*>(packets);
}

}  // extern "C"
