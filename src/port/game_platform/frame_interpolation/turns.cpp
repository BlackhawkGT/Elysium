#include "game_platform/frame_interpolation/internal.h"
extern "C" {
#include "player.h"
#include "random.h"
}

namespace frame_interpolation {

// The latest turn that holds it, so a turn inside another's counts as the inner one
const ObjectTurn* turn_of(const GameFrame& frame, const uint8_t* at, const uint8_t* ObjectTurn::*first,
                          const uint8_t* ObjectTurn::*end)
{
    auto next = std::upper_bound(frame.turns.begin(), frame.turns.end(), at,
                                 [first](const uint8_t* p, const ObjectTurn& turn) { return p < turn.*first; });
    while (next != frame.turns.begin()) {
        --next;
        if ((*next).*end && at < (*next).*end) {
            return &*next;
        }
    }
    return nullptr;
}

// Pairs each object's turns with its turns in the frame before, in order, and notes how far it came and the runs of
// the packet area it wrote, by place
void match_turns(GameFrame& now, const GameFrame& before)
{
    auto collect = [](const GameFrame& frame, std::vector<KeyedItem>& list) {
        list.clear();
        for (size_t i = 0; i < frame.turns.size(); ++i) {
            const ObjectTurn& turn = frame.turns[i];
            if (turn.placed) {
                list.push_back({{turn.owner, turn.generation, 0}, int(i)});
            }
        }
    };
    static std::vector<KeyedItem> earlier, later;
    collect(before, earlier);
    collect(now, later);
    each_key(earlier, later, [&](std::span<const KeyedItem> turns, std::span<const KeyedItem> found) {
        for (size_t n = 0; n < turns.size() && n < found.size(); ++n) {
            ObjectTurn& turn = now.turns[size_t(turns[n].item)];
            const ObjectTurn& then = before.turns[size_t(found[n].item)];
            const Vec3 apart = vec(then.place) - vec(turn.place);
            const Vec3 way{across_the_end(apart.x), across_the_end(apart.y), across_the_end(apart.z)};
            turn.paired = true;
            const size_t count = turn.points_end - turn.points_first, then_count = then.points_end - then.points_first;
            if (count > 0 && then_count > 0 && !turn.random && !then.random) {
                turn.points_before = long(then.points_first);
                turn.points_before_end = then.points_end;
            }
            store(way, turn.came);
        }
    });
    now.packet_owners.clear();
    now.packet_runs.clear();
    for (size_t i = 0; i < now.turns.size(); ++i) {
        const ObjectTurn& turn = now.turns[i];
        if (turn.packets_end > turn.packets_first) {
            now.packet_runs.push_back({turn.packets_first, turn.packets_end, i});
            if (turn.paired) {
                now.packet_owners.push_back({turn.packets_first, turn.packets_end, i});
            }
        }
    }
    auto by_place = [](const PacketOwner& a, const PacketOwner& b) { return a.first < b.first; };
    std::sort(now.packet_owners.begin(), now.packet_owners.end(), by_place);
    std::sort(now.packet_runs.begin(), now.packet_runs.end(), by_place);
}

// A point stored in the CPU's fast memory pairs only with one stored at the same place there, others (straight into
// packets) with each other
static const void* fast_memory_place(const StoredPoint& point)
{
    const auto* at = static_cast<const uint8_t*>(point.stored);
    const bool stored_there = at >= g_fastMemory && at < g_fastMemory + FAST_MEMORY_SIZE;
    return stored_there ? point.stored : nullptr;
}

// Points of numbered pieces pair with the same piece's points stored at the same place in the same order, and a piece
// that starts anew has none. The points before the first piece pair in order when both frames stored as many at the
// same places.
void pair_points(GameFrame& now, const GameFrame& before)
{
    now.point_partner.assign(now.points.size(), -1);
    for (ObjectTurn& turn : now.turns) {
        turn.points_paired = 0;
        if (turn.points_before < 0) {
            continue;
        }
        const size_t first = turn.points_first, then_first = size_t(turn.points_before);
        const size_t n = turn.points_end - first, m = turn.points_before_end - then_first;
        auto unnumbered = [](const GameFrame& frame, size_t from, size_t count) {
            size_t k = 0;
            while (k < count && frame.points[from + k].piece < 0) {
                ++k;
            }
            return k;
        };
        const size_t lead = unnumbered(now, first, n), then_lead = unnumbered(before, then_first, m);
        bool in_order = lead == then_lead;
        for (size_t i = 0; in_order && i < lead; ++i) {
            in_order = fast_memory_place(now.points[first + i]) == fast_memory_place(before.points[then_first + i]);
        }
        for (size_t i = 0; in_order && i < lead; ++i) {
            now.point_partner[first + i] = int32_t(then_first + i);
            ++turn.points_paired;
        }
        size_t j = then_lead;
        for (size_t i = lead; i < n;) {
            const int32_t piece = now.points[first + i].piece;
            size_t i_end = i;
            while (i_end < n && now.points[first + i_end].piece == piece) {
                ++i_end;
            }
            while (j < m && before.points[then_first + j].piece < piece) {
                ++j;
            }
            size_t j_end = j;
            while (j_end < m && before.points[then_first + j_end].piece == piece) {
                ++j_end;
            }
            for (size_t a = i; a < i_end && !now.points[first + a].starts; ++a) {
                const void* place = fast_memory_place(now.points[first + a]);
                int times = 0;
                for (size_t b = i; b < a; ++b) {
                    times += fast_memory_place(now.points[first + b]) == place ? 1 : 0;
                }
                for (size_t b = j; b < j_end; ++b) {
                    if (fast_memory_place(before.points[then_first + b]) == place && times-- == 0) {
                        now.point_partner[first + a] = int32_t(then_first + b);
                        ++turn.points_paired;
                        break;
                    }
                }
            }
            i = i_end;
            j = j_end;
        }
    }
}

// Where each paired point starts from in the frames and how far it goes, in the world
void find_starts(GameFrame& now, const GameFrame& before)
{
    const size_t count = now.points.size();
    now.point_starts.assign(count, Vec3{0, 0, 0});
    now.point_moves.assign(count, Vec3{0, 0, 0});
    now.point_goes.assign(count, 0);
    for (size_t i = 0; i < count; ++i) {
        const StoredPoint& point = now.points[i];
        if (now.point_partner[i] < 0 || point.distance <= 0) {
            continue;
        }
        const size_t partner = size_t(now.point_partner[i]);
        if (partner >= before.points.size()) {
            continue;
        }
        const StoredPoint& then = before.points[partner];
        const ViewCamera& to = now.cameras[point.role];
        const ViewCamera& from = before.cameras[then.role];
        if (then.distance <= 0 || !to.known || !from.known || to.map_scale_shift != from.map_scale_shift ||
            to.h <= 0 || from.h <= 0) {
            continue;
        }
        const Vec3 start = into_world(from, in_front_of(from, then));
        now.point_starts[i] = start;
        now.point_moves[i] = into_world(to, in_front_of(to, point)) - start;
        now.point_goes[i] = 1;
    }
}

static const ObjectTurn* turn_in_runs(const GameFrame& frame, const std::vector<PacketOwner>& runs, const void* packet)
{
    const auto* at = static_cast<const uint8_t*>(packet);
    const auto next = std::upper_bound(runs.begin(), runs.end(), at,
                                       [](const uint8_t* p, const PacketOwner& run) { return p < run.first; });
    if (next == runs.begin() || at >= (next - 1)->end) {
        return nullptr;
    }
    return &frame.turns[(next - 1)->turn];
}

// Null when it wasn't written in an object's turn
const ObjectTurn* writer_of(const GameFrame& frame, const void* packet)
{
    return turn_in_runs(frame, frame.packet_runs, packet);
}

// When the object had a turn in the frame before
const ObjectTurn* packet_turn(const GameFrame& frame, const void* packet)
{
    return turn_in_runs(frame, frame.packet_owners, packet);
}

const PointMove* point_move(const void* packet, int item, const void* follows)
{
    static PointMove move;
    const GameFrame& frame = g_game_frames[g_drawn];
    if (g_progress >= 1) {
        return nullptr;
    }
    bool map_units = false;
    int role = packet_role(frame, static_cast<const uint8_t*>(packet));
    if (item >= 0 && size_t(item) < frame.items.size()) {
        const Item& owner = frame.items[size_t(item)];
        if (owner.kind == ItemKind::kModel) {
            role = frame.model_parts[frame.list_indexes[size_t(item)]].role;
            if (role < 0) {
                return nullptr;
            }
        }
        map_units = owner.kind == ItemKind::kTile;
    }
    const FrameCamera& smooth_camera = g_frames[role];
    // How far the packet goes in the world between the frames. A shadow goes with its caster's first part, and what an
    // object drew in its turn goes with the object.
    Vec3 way{0, 0, 0};
    if (follows && !frame.cut[1]) {
        for (const ModelParts& model : frame.model_parts) {
            if (model.key.owner != follows || !model.paired || model.part_count == 0) {
                continue;
            }
            const Part& part = frame.parts[model.first_part];
            if (part.path.moves) {
                float turn[9], place[3];
                part_between(part.path, g_progress, turn, place);
                way = {place[0] - float(part.place[0]), 0, place[2] - float(part.place[2])};
            }
            break;
        }
    } else if (!frame.cut[1]) {
        // An object's place is in the game's units, which the camera sees scaled up by the map's scale
        if (const ObjectTurn* turn = packet_turn(frame, packet)) {
            way = vec(turn->came) * (float(1 << frame.cameras[role].map_scale_shift) * (1 - g_progress));
        }
    }
    const bool goes = way.x != 0 || way.y != 0 || way.z != 0;
    if (!smooth_camera.moves && !(goes && frame.cameras[role].known)) {
        return nullptr;
    }
    float camera_turn[9];
    if (smooth_camera.moves) {
        std::memcpy(move.turn, smooth_camera.shift_turn, sizeof(move.turn));
        std::memcpy(move.place, map_units ? smooth_camera.shift_map : smooth_camera.shift_models, sizeof(move.place));
        std::memcpy(camera_turn, smooth_camera.turn, sizeof(camera_turn));
    } else {
        static const float kStill[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
        std::memcpy(move.turn, kStill, sizeof(move.turn));
        move.place[0] = move.place[1] = move.place[2] = 0;
        game_turn(frame.cameras[role].turn, camera_turn);
    }
    if (goes) {
        store(vec(move.place) + apply(camera_turn, way), move.place);
    }
    const ViewCamera& camera = frame.cameras[1];
    move.h = float(camera.h);
    move.center_x = float(camera.center_x);
    move.center_y = float(camera.center_y);
    return &move;
}

LastStoredPoint g_last_stored_point;
int32_t g_point_piece = -1;
bool g_point_starts = false;

int32_t note_stored_point(const void* stored, uint32_t position, float x, float y, float distance)
{
    g_last_stored_point = LastStoredPoint{position, y, distance > 0 && std::isfinite(y)};
    GameFrame& frame = g_game_frames[g_building];
    if (frame.open_turns.empty() || frame.points_skipped) {
        return -1;
    }
    const size_t index = frame.open_turns.back();
    ObjectTurn& turn = frame.turns[index];
    const uint32_t seeds[2] = {g_randomSeed, Ps1RandomSeed()};
    if (frame.points.size() == turn.points_first) {
        std::copy_n(seeds, 2, turn.seeds);
    } else if (seeds[0] != turn.seeds[0] || seeds[1] != turn.seeds[1]) {
        turn.random = true;
    }
    const bool finite = std::isfinite(x) && std::isfinite(y);
    frame.points.push_back(StoredPoint{stored, position, finite ? x : 0, finite ? y : 0, finite ? distance : 0,
                                       uint32_t(index), uint8_t(frame.camera_updated ? 1 : 0), g_point_piece,
                                       g_point_starts});
    return int32_t(frame.points.size() - 1);
}

bool corner_path(int32_t point, float& dx, float& dy, float& depth)
{
    return g_progress < 1 && point >= 0 && point_path(g_game_frames[g_drawn], size_t(point), dx, dy, depth, false);
}

// Where a moved corner goes, on the chip's whole pixels when the corners are
float gte_corner(float view, float scale, float center)
{
    const float place = gte_place(view, scale, center);
    return g_chipCorners ? std::floor(place) : place;
}

// The same for a point that lies at x on the screen, `distance` away
float gte_pixel(float x, float center, float h, float distance)
{
    const float scale = gte_scale(h, distance);
    return gte_corner((x - center) / scale, scale, center);
}

bool corner_move(const void* packet, int32_t found, float& dx, float& dy)
{
    const GameFrame& frame = g_game_frames[g_drawn];
    if (g_progress >= 1 || found < 0) {
        return false;
    }
    float depth;
    if (point_path(frame, size_t(found), dx, dy, depth, true)) {
        return true;
    }
    // A point without a path of its own moves with the camera and its object
    const StoredPoint& point = frame.points[size_t(found)];
    const PointMove* move = point_move(packet, -1, nullptr);
    float x = point.x, y = point.y, distance = point.distance;
    if (!move || !move->apply(x, y, distance)) {
        return false;
    }
    dx = gte_pixel(x, move->center_x, move->h, distance) - gte_pixel(point.x, move->center_x, move->h, point.distance);
    dy = gte_pixel(y, move->center_y, move->h, distance) - gte_pixel(point.y, move->center_y, move->h, point.distance);
    return true;
}

bool point_path(const GameFrame& frame, size_t found, float& dx, float& dy, float& depth, bool limited)
{
    const StoredPoint& point = frame.points[found];
    if (found >= frame.point_goes.size() || !frame.point_goes[found] || frame.cut[point.role]) {
        return false;
    }
    const ViewCamera& to = frame.cameras[point.role];
    const float h = float(to.h), center_x = float(to.center_x), center_y = float(to.center_y);
    const Vec3 now = in_front_of(to, point);
    const Vec3 start = out_of_world(to, frame.point_starts[found]);
    const Vec3 way = frame.point_moves[found];
    // A point that stays keeps its place exactly, without the trip through the world
    Vec3 middle = way.x == 0 && way.y == 0 && way.z == 0 ? now : lerp(start, now, g_progress);
    const FrameCamera& smooth_camera = g_frames[point.role];
    if (smooth_camera.moves) {
        middle = apply(smooth_camera.shift_turn, middle) + vec(smooth_camera.shift_models);
    }
    if (middle.z <= 0) {
        return false;
    }
    const float scale = gte_scale(h, middle.z);
    if (limited) {
        const float from = gte_scale(h, now.z);
        dx = gte_corner(middle.x, scale, center_x) - gte_corner(now.x, from, center_x);
        dy = gte_corner(middle.y, scale, center_y) - gte_corner(now.y, from, center_y);
    } else {
        dx = middle.x * scale + center_x - point.x;
        dy = middle.y * scale + center_y - point.y;
    }
    depth = middle.z;
    return true;
}

bool PointMove::apply(float& x, float& y, float& depth) const
{
    if (h <= 0 || depth <= 0) {
        return false;
    }
    const float from = gte_scale(h, depth);
    const Vec3 point{(x - center_x) / from, (y - center_y) / from, depth};
    const Vec3 moved = scene_math::apply(turn, point) + vec(place);
    if (moved.z <= 0) {
        return false;
    }
    const float to = gte_scale(h, moved.z);
    x = moved.x * to + center_x;
    y = moved.y * to + center_y;
    depth = moved.z;
    return true;
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIObjectTurn(const void* object, int place)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    TakeStaleValues(object);
    const uint32_t generation = generation_of(object);
    spawn_menu::keep_object(object, generation);
    frame.open_turns.push_back(frame.turns.size());
    const auto* pulses = pulsing_shapes_end();
    ObjectTurn& turn =
        frame.turns.emplace_back(ObjectTurn{object, generation, effect_queue_end(), nullptr, pulses, nullptr});
    turn.packets_first = next_packet();
    turn.place_kind = place;
    turn.update = ObjectUpdateFunction(object, &turn.list, &turn.index);
    turn.points_first = turn.points_end = frame.points.size();
    g_point_piece = -1;
    g_point_starts = false;
}

const void* FIObjectBeingUpdated(void)
{
    using namespace frame_interpolation;
    const GameFrame& frame = g_game_frames[g_building];
    return frame.open_turns.empty() ? nullptr : frame.turns[frame.open_turns.back()].owner;
}

void FIPointPiece(int piece, int starts)
{
    frame_interpolation::g_point_piece = piece;
    frame_interpolation::g_point_starts = starts != 0;
}

void EndFIObjectTurn(void)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (frame.open_turns.empty()) {
        return;
    }
    ObjectTurn& turn = frame.turns[frame.open_turns.back()];
    turn.end = effect_queue_end();
    turn.pulse_end = pulsing_shapes_end();
    turn.packets_end = next_packet();
    turn.points_end = frame.points.size();
    // Placed during its turn, it doesn't pair with its turn in the frame before
    turn.generation = generation_of(turn.owner);
    frame.points_skipped = false;
    g_point_piece = -1;
    g_point_starts = false;
    // Its place after its turn, unless it removed itself. Every list's objects begin alike; units and small entities
    // keep their place in whole units, at the same place in both.
    const auto* body = static_cast<const EntityBody*>(turn.owner);
    if (turn.place_kind != TURN_WITHOUT_PLACE && (body->flags & ENTITY_ACTIVE) && (body->engineFlags & ENGINE_UPDATE)) {
        if (turn.place_kind == TURN_PLACE_FIXED) {
            turn.place[0] = float(body->position.components.x.value) / 65536;
            turn.place[1] = float(body->position.components.y.value) / 65536;
            turn.place[2] = float(body->position.components.z.value) / 65536;
        } else {
            const ShortVector& place = static_cast<const Unit*>(turn.owner)->position;
            turn.place[0] = float(place.x);
            turn.place[1] = float(place.y);
            turn.place[2] = float(place.z);
        }
        turn.placed = true;
    }
    frame.open_turns.pop_back();
}

}  // extern "C"
