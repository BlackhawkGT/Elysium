#include "game_platform/frame_interpolation/internal.h"

#include <numeric>

namespace frame_interpolation {

// A part turning further than this in one frame takes its new pose at once, so that for example MegaMan's head
// doesn't go through his body.
constexpr float kPartJump = 2.0f;  // radians

ViewCamera read_view_camera()
{
    ViewCamera camera;
    camera.known = true;
    std::memcpy(camera.turn, g_viewMatrix.rotation, sizeof(camera.turn));
    std::memcpy(camera.models_place, g_viewMatrix.translation, sizeof(camera.models_place));
    std::memcpy(camera.map_place, g_mapViewTranslation, sizeof(camera.map_place));
    camera.map_scale_shift = g_mapScaleShift;
    camera.h = g_geometry.h;
    camera.center_x = g_geometry.ofx >> 16;
    camera.center_y = g_geometry.ofy >> 16;
    return camera;
}

bool same_view(const ViewCamera& a, const ViewCamera& b)
{
    return std::memcmp(a.turn, b.turn, sizeof(a.turn)) == 0 &&
           std::memcmp(a.models_place, b.models_place, sizeof(a.models_place)) == 0 &&
           std::memcmp(a.map_place, b.map_place, sizeof(a.map_place)) == 0;
}

void take_orbit(ViewCamera& camera, const ViewCamera& made)
{
    if (!made.orbit || !same_view(camera, made)) {
        return;
    }
    camera.orbit = true;
    camera.scene = made.scene;
    std::memcpy(camera.target, made.target, sizeof(camera.target));
    camera.distance = made.distance;
    std::memcpy(camera.angles, made.angles, sizeof(camera.angles));
    camera.shake = made.shake;
}

bool same_camera(const Camera& camera, const ViewCamera& view)
{
    return view.known && std::memcmp(camera.turn, view.turn, sizeof(camera.turn)) == 0 &&
           std::memcmp(camera.place, view.models_place, sizeof(camera.place)) == 0;
}

// By when the packet was written
int packet_role(const GameFrame& frame, const uint8_t* packet)
{
    return frame.camera_updated && packet >= frame.packets_start && packet < frame.update_mark ? 0 : 1;
}

int model_role(const GameFrame& frame, const ModelParts& model)
{
    const int role = packet_role(frame, model.first);
    return same_camera(model.camera, frame.cameras[role])       ? role
           : same_camera(model.camera, frame.cameras[1 - role]) ? 1 - role
                                                                : -1;
}

// Angles in 4096ths of a turn
struct OrbitPose {
    Vec3 target;
    float distance;
    float angles[3];
};

OrbitPose pose_of(const ViewCamera& camera)
{
    return {{float(camera.target[0]), float(camera.target[1]), float(camera.target[2])},
            float(camera.distance),
            {float(camera.angles[0]), float(camera.angles[1]), float(camera.angles[2])}};
}

// With a scene's fractions past its distance and angles
OrbitPose exact_pose(const ViewCamera& camera)
{
    OrbitPose pose = pose_of(camera);
    pose.distance += camera.pose_fraction[0];
    pose.angles[0] += camera.pose_fraction[1];
    pose.angles[1] += camera.pose_fraction[2];
    return pose;
}

// An angle in 4096ths of a turn, taken the shorter way round
float half_turn(float angle)
{
    return angle - 4096.0f * std::floor((angle + 2048.0f) / 4096.0f);
}

// As SetOrbitCamera makes it, in floats, from RotMatrixYXZ of the pitch turned over, the yaw and the roll, transposed
void orbit_camera(const OrbitPose& pose, float* turn, float* place)
{
    constexpr float kTurn = float(portable_math::kGameAngleStep);
    const float yaw = pose.angles[0] * kTurn, pitch = pose.angles[1] * kTurn, roll = pose.angles[2] * kTurn;
    const float sx = portable_math::sin(-pitch), cx = portable_math::cos(-pitch);
    const float sy = portable_math::sin(yaw), cy = portable_math::cos(yaw);
    const float sz = portable_math::sin(roll), cz = portable_math::cos(roll);
    const float m[9] = {cy * cz + sy * sx * sz, sy * sx * cz - cy * sz, sy * cx, sz * cx, cz * cx, -sx,
                        cy * sx * sz - sy * cz, sy * sz + cy * sx * cz, cy * cx};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            turn[r * 3 + c] = m[c * 3 + r];
        }
    }
    const Vec3 to_camera = Vec3{sy * portable_math::cos(pitch) * pose.distance, portable_math::sin(pitch) * pose.distance,
                                cy * portable_math::cos(pitch) * pose.distance} -
                           pose.target;
    store(apply(turn, to_camera), place);
}

Vec3 to_vec(const int32_t* v)
{
    return {float(v[0]), float(v[1]), float(v[2])};
}

void game_turn(const int16_t* turn, float* out)
{
    for (int i = 0; i < 9; ++i) {
        out[i] = float(turn[i]) / 4096.0f;
    }
}

// Where a camera stands, from its turn undone and its place
Vec3 standing(const float* inverse_turn, const int32_t* place)
{
    return apply(inverse_turn, to_vec(place)) * -1;
}

// When the game set both with SetOrbitCamera the camera goes around its circle, since a straight line between the
// places would swell the world. The game's rounding is spread over the frame.
FrameCamera frame_camera(const ViewCamera& a, const ViewCamera& b, bool cut, float t)
{
    FrameCamera smooth_camera;
    if (!a.known || !b.known || cut || t >= 1 || a.map_scale_shift != b.map_scale_shift) {
        return smooth_camera;
    }
    float game_a[9], game_b[9], inverse_b[9];
    game_turn(a.turn, game_a);
    game_turn(b.turn, game_b);
    if (!invert(game_b, inverse_b)) {
        return smooth_camera;
    }
    const float scale = float(1 << b.map_scale_shift);
    if (a.orbit && b.orbit) {
        float own_a[9], place_a[3], own_b[9], place_b[3], own[9], place[3];
        const OrbitPose from = pose_of(a), to = pose_of(b);
        orbit_camera(from, own_a, place_a);
        orbit_camera(to, own_b, place_b);
        // The frame goes between the scenes' exact distances and angles, with the game's matrices deciding what
        // differs.
        const OrbitPose exact_from = exact_pose(a), exact_to = exact_pose(b);
        OrbitPose pose = exact_from;
        pose.target = lerp(from.target, to.target, t);
        pose.distance += (exact_to.distance - exact_from.distance) * t;
        for (int i = 0; i < 3; ++i) {
            pose.angles[i] += half_turn(exact_to.angles[i] - exact_from.angles[i]) * t;
        }
        orbit_camera(pose, own, place);
        for (int i = 0; i < 9; ++i) {
            smooth_camera.turn[i] = own[i] + (game_a[i] - own_a[i]) * (1 - t) + (game_b[i] - own_b[i]) * t;
        }
        for (int i = 0; i < 3; ++i) {
            smooth_camera.map_place[i] =
                place[i] + (float(a.map_place[i]) - place_a[i]) * (1 - t) + (float(b.map_place[i]) - place_b[i]) * t;
            smooth_camera.models_place[i] = place[i] * scale +
                                            (float(a.models_place[i]) - place_a[i] * scale) * (1 - t) +
                                            (float(b.models_place[i]) - place_b[i] * scale) * t;
        }
    } else {
        const Quaternion turn_a = from_rotation(game_a), turn_b = from_rotation(game_b);
        float inverse_a[9];
        if (!invert(game_a, inverse_a)) {
            return smooth_camera;
        }
        const Vec3 map_a = standing(inverse_a, a.map_place), map_b = standing(inverse_b, b.map_place);
        const Vec3 models_a = standing(inverse_a, a.models_place), models_b = standing(inverse_b, b.models_place);
        float own_a[9], own_b[9];
        to_rotation(turn_a, own_a);
        to_rotation(turn_b, own_b);
        to_rotation(slerp(turn_a, turn_b, t), smooth_camera.turn);
        for (int i = 0; i < 9; ++i) {
            smooth_camera.turn[i] += (game_a[i] - own_a[i]) * (1 - t) + (game_b[i] - own_b[i]) * t;
        }
        store(apply(smooth_camera.turn, lerp(map_a, map_b, t)) * -1, smooth_camera.map_place);
        store(apply(smooth_camera.turn, lerp(models_a, models_b, t)) * -1, smooth_camera.models_place);
    }
    // A scene's camera stands where its fractions put it, past the whole units the game placed it at
    const Vec3 past = apply(smooth_camera.turn, lerp(vec(a.fraction), vec(b.fraction), t));
    store(vec(smooth_camera.map_place) - past, smooth_camera.map_place);
    store(vec(smooth_camera.models_place) - past * scale, smooth_camera.models_place);
    multiply(smooth_camera.turn, inverse_b, smooth_camera.shift_turn);
    store(vec(smooth_camera.models_place) - apply(smooth_camera.shift_turn, to_vec(b.models_place)),
          smooth_camera.shift_models);
    store(vec(smooth_camera.map_place) - apply(smooth_camera.shift_turn, to_vec(b.map_place)), smooth_camera.shift_map);
    smooth_camera.moves = true;
    return smooth_camera;
}

struct Pose {
    int16_t turn[9];
    int16_t place[3];
};

// Ends on the pose nearest to `from` that looks the same as `turn`, so a spin its animation loops back goes on
void keep_spinning(const float* from, float* turn, const SpinningPart& spin)
{
    const auto nearness = [&](const float* pose) { return std::inner_product(pose, pose + 9, from, 0.0f); };
    float nearest[9];
    std::memcpy(nearest, turn, sizeof(nearest));
    for (int i = 1; i < spin.fraction; ++i) {
        float step[9], pose[9];
        to_rotation(turn_about(spin.axis, 2 * portable_math::kPi * i / spin.fraction), step);
        multiply(turn, step, pose);
        if (nearness(pose) > nearness(nearest)) {
            std::memcpy(nearest, pose, sizeof(nearest));
        }
    }
    std::memcpy(turn, nearest, sizeof(nearest));
}

// From the pose `frames` frames back. A part that turns too far, or inside out, jumps there at once.
void plan_path(const Pose& before, int frames, Part& drawn, const Actor* actor,
               const std::vector<SpinningPart>& spins)
{
    PartPath& path = drawn.path;
    path = PartPath{};
    path.frames = float(frames);
    float turns[2][9];
    game_turn(before.turn, turns[0]);
    game_turn(drawn.turn, turns[1]);
    for (const SpinningPart& spin : spins) {
        if (drawn.joint == GetModelPartMatrix(const_cast<Actor*>(actor), spin.joint)) {
            keep_spinning(turns[0], turns[1], spin);
        }
    }
    const int16_t* const places[2] = {before.place, drawn.place};
    for (int end = 0; end < 2; ++end) {
        const float* const turn = turns[end];
        float rebuilt[9];
        if (!split_scale(turn, path.turn[end], path.scale[end])) {
            return;
        }
        join_scale(path.turn[end], path.scale[end], rebuilt);
        for (int i = 0; i < 9; ++i) {
            path.rounding[end][i] = turn[i] - rebuilt[i];
        }
        for (int i = 0; i < 3; ++i) {
            path.place[end][i] = float(places[end][i]);
        }
    }
    for (int i = 0; i < 3; ++i) {
        if ((path.scale[0][i] < 0) != (path.scale[1][i] < 0)) {
            return;
        }
    }
    for (int i = 0; i < 3; ++i) {
        path.place[0][i] = path.place[1][i] - across_the_end(path.place[1][i] - path.place[0][i]);
    }
    path.moves = true;
    path.turns = angle_between(path.turn[0], path.turn[1]) <= kPartJump * path.frames;
}

// When its earlier pose is further back it goes along its path at its own pace. A part that turns too far for a frame
// takes its new turn at once (MegaMan's firing arm), but its place still goes between the ends.
void part_between(const PartPath& path, float progress, float* turn, float* place)
{
    const float t = (path.frames - 1 + progress) / path.frames;
    const float u = path.turns ? t : 1;
    float scale[3];
    for (int i = 0; i < 3; ++i) {
        scale[i] = path.scale[0][i] + (path.scale[1][i] - path.scale[0][i]) * u;
        place[i] = path.place[0][i] + (path.place[1][i] - path.place[0][i]) * t;
    }
    join_scale(slerp(path.turn[0], path.turn[1], u), scale, turn);
    for (int i = 0; i < 9; ++i) {
        turn[i] += path.rounding[0][i] * (1 - u) + path.rounding[1][i] * u;
    }
}

// Kept while the object stays the same, so a model that goes undrawn (MegaMan blinks 2 frames on and 2 off after a
// hit) goes on from where it was
struct KeptPart {
    const void* joint;
    Pose pose;
};

struct KeptModel {
    uint32_t frame = 0;
    std::vector<KeptPart> parts;
};

std::unordered_map<ModelKey, KeptModel, ModelKeyHash> g_kept;

uint32_t g_frame_number = 0;

// FICameraCut was called and the game hasn't made its next camera yet
bool g_camera_placed = false;

void match_models(GameFrame& now)
{
    ++g_frame_number;
    for (ModelParts& model : now.model_parts) {
        model.paired = false;
        const auto found = model.key.owner ? g_kept.find(model.key) : g_kept.end();
        if (found == g_kept.end()) {
            continue;
        }
        const KeptModel& kept = found->second;
        const int frames = int(g_frame_number - kept.frame);
        static const std::vector<SpinningPart> none;
        const auto* const actor = static_cast<const Actor*>(model.key.owner);
        const bool animated = model.part_count > 0 && actor >= g_actors && actor < std::end(g_actors);
        const std::vector<SpinningPart>& spins =
            animated ? spinning_parts(*actor, now.parts[model.first_part].model_data) : none;
        // A part pairs with the one on its joint; parts on one joint pair in the order they were drawn
        for (size_t p = 0; p < model.part_count; ++p) {
            Part& part = now.parts[model.first_part + p];
            int earlier = 0;
            for (size_t q = 0; q < p; ++q) {
                earlier += now.parts[model.first_part + q].joint == part.joint ? 1 : 0;
            }
            for (const KeptPart& before : kept.parts) {
                if (before.joint == part.joint && earlier-- == 0) {
                    plan_path(before.pose, frames, part, actor, spins);
                    model.paired = true;
                    break;
                }
            }
        }
    }
    for (const ModelParts& model : now.model_parts) {
        if (!model.key.owner) {
            continue;
        }
        KeptModel& kept = g_kept[model.key];
        kept.frame = g_frame_number;
        kept.parts.resize(model.part_count);
        for (size_t p = 0; p < model.part_count; ++p) {
            const Part& part = now.parts[model.first_part + p];
            kept.parts[p].joint = part.joint;
            std::memcpy(kept.parts[p].pose.turn, part.turn, sizeof(part.turn));
            std::memcpy(kept.parts[p].pose.place, part.place, sizeof(part.place));
        }
    }
    for (auto kept = g_kept.begin(); kept != g_kept.end();) {
        kept = generation_of(kept->first.owner) != kept->first.generation ? g_kept.erase(kept) : std::next(kept);
    }
}

// After a walk-through exit the frame before is moved by the game's offset (rebase), as if the world had been there.
// The cameras take the offset as their view sees it.
void shift_camera(Camera& camera, Vec3 offset)
{
    float turn[9];
    game_turn(camera.turn, turn);
    const Vec3 seen = apply(turn, offset) * float(1 << camera.map_scale_shift);
    camera.place[0] -= int32_t(std::lround(seen.x));
    camera.place[1] -= int32_t(std::lround(seen.y));
    camera.place[2] -= int32_t(std::lround(seen.z));
}

void shift_view(ViewCamera& camera, Vec3 offset)
{
    if (!camera.known) {
        return;
    }
    float turn[9];
    game_turn(camera.turn, turn);
    const Vec3 seen = apply(turn, offset);
    const Vec3 models = seen * float(1 << camera.map_scale_shift);
    camera.models_place[0] -= int32_t(std::lround(models.x));
    camera.models_place[1] -= int32_t(std::lround(models.y));
    camera.models_place[2] -= int32_t(std::lround(models.z));
    camera.map_place[0] -= int32_t(std::lround(seen.x));
    camera.map_place[1] -= int32_t(std::lround(seen.y));
    camera.map_place[2] -= int32_t(std::lround(seen.z));
    camera.target[0] += int32_t(offset.x);
    camera.target[1] += int32_t(offset.y);
    camera.target[2] += int32_t(offset.z);
}

void shift_kept(const int32_t* by)
{
    for (auto& [key, kept] : g_kept) {
        for (KeptPart& part : kept.parts) {
            for (int i = 0; i < 3; ++i) {
                part.pose.place[i] = int16_t(part.pose.place[i] + by[i]);
            }
        }
    }
}

bool new_area(const GameFrame& now, const GameFrame& before)
{
    return now.area_known && before.area_known && now.area != before.area && !now.shifted;
}

// Whether the frames between don't go from the camera before to `view`
bool camera_cut(const GameFrame& now, const GameFrame& before, const ViewCamera& view)
{
    return new_area(now, before) || before.new_area || view.map_scale_shift != before.cameras[1].map_scale_shift ||
           (now.camera_snapped && !same_view(view, before.cameras[1]));
}

CameraChange camera_change_being_built()
{
    const GameFrame& now = g_game_frames[g_building];
    const GameFrame& drawn = g_game_frames[g_drawn];
    const ViewCamera view = read_view_camera();
    ViewCamera before = drawn.cameras[1];
    if (!before.known || camera_cut(now, drawn, view)) {
        return {};
    }
    if (now.shifted) {
        shift_view(before, to_vec(now.shift));  // as begin_frame_draws does once the frame is built
    }
    float turn_before[9], turn_now[9], inverse_before[9], inverse_now[9];
    game_turn(before.turn, turn_before);
    game_turn(view.turn, turn_now);
    if (!invert(turn_before, inverse_before) || !invert(turn_now, inverse_now)) {
        return {};
    }
    return {angle_between(from_rotation(turn_before), from_rotation(turn_now)),
            length(standing(inverse_now, view.map_place) - standing(inverse_before, before.map_place))};
}

void finish_frame(GameFrame& now, const GameFrame& before)
{
    now.cameras[1] = read_view_camera();
    // A frame that made no camera keeps the one before
    take_orbit(now.cameras[1], now.made.orbit ? now.made : before.cameras[1]);
    if (now.scene_fraction_view.known && same_view(now.cameras[1], now.scene_fraction_view)) {
        std::copy_n(now.scene_fraction, 3, now.cameras[1].fraction);
        std::copy_n(now.scene_pose_fraction, 3, now.cameras[1].pose_fraction);
    }
    if (now.camera_updated) {
        take_orbit(now.cameras[0], before.cameras[1]);
        if (same_view(now.cameras[0], before.cameras[1])) {
            std::copy_n(before.cameras[1].fraction, 3, now.cameras[0].fraction);
            std::copy_n(before.cameras[1].pose_fraction, 3, now.cameras[0].pose_fraction);
        }
    } else {
        now.cameras[0] = now.cameras[1];
    }
    now.new_area = new_area(now, before);
    now.cut[1] = camera_cut(now, before, now.cameras[1]);
    now.cut[0] = now.camera_updated ? before.cut[1] || now.new_area : now.cut[1];
    static std::vector<KeyedItem> owned;
    owned.clear();
    for (size_t m = 0; m < now.model_parts.size(); ++m) {
        ModelParts& model = now.model_parts[m];
        model.role = model_role(now, model);
        if (model.key.owner) {
            owned.push_back({{model.key.owner, 0, 0}, int(m)});
        }
    }
    // Each model's count among its owner's, in the order drawn
    std::sort(owned.begin(), owned.end());
    uint32_t count = 0;
    for (size_t n = 0; n < owned.size(); ++n) {
        count = n > 0 && owned[n].key == owned[n - 1].key ? count + 1 : 0;
        now.model_parts[size_t(owned[n].item)].key.count = count;
    }
}

// The tiles and the pieces are both drawn with the models' camera, whose place is the map's times the map's scale
View map_view(const GameFrame& frame, const Item& item, const MapDraw& draw)
{
    const int role = packet_role(frame, item.first);
    const FrameCamera& smooth_camera = g_frames[role];
    if (!smooth_camera.moves || std::memcmp(draw.turn, frame.cameras[role].turn, sizeof(draw.turn)) != 0) {
        return gte_view(draw.turn, draw.place, false);
    }
    View view{};
    float turn[9];
    game_turn(draw.turn, turn);
    multiply(smooth_camera.shift_turn, turn, view.turn);
    store(apply(smooth_camera.shift_turn, to_vec(draw.place)) + vec(smooth_camera.shift_models), view.place);
    return view;
}

View model_view(const ModelParts& model, const Part& part, bool parts_move)
{
    const FrameCamera* const camera =
        model.role >= 0 && g_frames[model.role].moves ? &g_frames[model.role] : nullptr;
    const bool part_moves = parts_move && part.path.moves;
    if (!camera && !part_moves) {
        return part_view(model.camera, part, false);
    }
    float camera_turn[9], camera_place[3], part_turn[9], part_place[3];
    if (camera) {
        std::memcpy(camera_turn, camera->turn, sizeof(camera_turn));
        std::memcpy(camera_place, camera->models_place, sizeof(camera_place));
    } else {
        game_turn(model.camera.turn, camera_turn);
        store(to_vec(model.camera.place), camera_place);
    }
    if (part_moves) {
        part_between(part.path, g_progress, part_turn, part_place);
    } else {
        game_turn(part.turn, part_turn);
        for (int i = 0; i < 3; ++i) {
            part_place[i] = float(part.place[i]);
        }
    }
    View view{};
    multiply(camera_turn, part_turn, view.turn);
    store(apply(camera_turn, vec(part_place)) + vec(camera_place), view.place);
    return view;
}

// Both in the models' units
Vec3 into_world(const ViewCamera& camera, Vec3 point)
{
    float turn[9], back[9];
    game_turn(camera.turn, turn);
    return invert(turn, back) ? apply(back, point - to_vec(camera.models_place)) : point;
}

Vec3 out_of_world(const ViewCamera& camera, Vec3 point)
{
    float turn[9];
    game_turn(camera.turn, turn);
    return apply(turn, point) + to_vec(camera.models_place);
}

Vec3 in_front_of(const ViewCamera& camera, const StoredPoint& point)
{
    const float scale = gte_scale(float(camera.h), point.distance);
    return {(point.x - float(camera.center_x)) / scale, (point.y - float(camera.center_y)) / scale, point.distance};
}

}  // namespace frame_interpolation

extern "C" {

void FICameraShake(int shake)
{
    frame_interpolation::g_game_frames[frame_interpolation::g_building].shake = shake;
}

void FISceneCamera(int shake)
{
    frame_interpolation::GameFrame& frame = frame_interpolation::g_game_frames[frame_interpolation::g_building];
    frame.shake = shake;
    frame.scene_camera = true;
}

void FIOrbitCamera(const int* target, int distance, unsigned yaw, unsigned pitch, unsigned roll)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    ViewCamera& made = frame.made;
    made = read_view_camera();
    made.orbit = true;
    made.scene = frame.scene_camera;
    std::memcpy(made.target, target, sizeof(made.target));
    made.distance = distance;
    made.angles[0] = int32_t(yaw & 0xFFF);
    made.angles[1] = int32_t(pitch & 0xFFF);
    made.angles[2] = int32_t(roll & 0xFFF);
    made.shake = frame.shake;
    frame.camera_snapped |= g_camera_placed;
    g_camera_placed = false;
    // The shake and the scene's mark are for this camera only
    frame.shake = 0;
    frame.scene_camera = false;
}

namespace {

// The angle ratan2 gives in 4096ths of a turn, with its table read between its entries
double ratan2_between(double y, double x)
{
    const double up = std::fabs(y), across = std::fabs(x);
    if (up == 0 && across == 0) {
        return 0;
    }
    auto table = [](double slope) {
        const double whole = std::floor(slope);
        const int at = int(whole);
        return at >= 1024 ? double(ratan_tbl[1024])
                          : ratan_tbl[at] + double(ratan_tbl[at + 1] - ratan_tbl[at]) * (slope - whole);
    };
    double angle = up < across ? table(up * 1024 / across) : 1024 - table(across * 1024 / up);
    if (x < 0) {
        angle = 2048 - angle;
    }
    return y < 0 ? -angle : angle;
}

struct LookAt {
    double distance, yaw, pitch;
};

// The distance and angles SetCameraLookAt gives SetOrbitCamera, worked out the same way in fractions
LookAt look_at(const double* target, const double* eye)
{
    const double x = eye[0] - target[0], z = eye[2] - target[2];
    const double distance = std::sqrt(x * x + z * z);
    return {distance, ratan2_between(x, z) + 2048, -ratan2_between(eye[1] - target[1], distance)};
}

}  // namespace

void FISceneCameraExact(void)
{
    using namespace frame_interpolation;
    const int* const focus = g_sceneCamera.focus;
    const bool looks_from = g_sceneCamera.usesPosition != 0;
    const int* const view = looks_from ? g_sceneCamera.position : &g_sceneCamera.heading;
    GameFrame& frame = g_game_frames[g_building];
    const float(&glide)[2][3] = frame.scene_glide;
    for (int i = 0; i < 3; ++i) {
        frame.scene_fraction[i] = float(focus[i] & 0xFFFF) / 65536.0f + glide[0][i];
    }
    float* const pose = frame.scene_pose_fraction;
    if (!looks_from) {
        // Its heading, pitch and distance in 16.16
        pose[0] = float(view[2] & 0xFFFF) / 65536.0f + glide[1][2];
        pose[1] = float(view[0] & 0xFFFF) / 65536.0f + glide[1][0];
        pose[2] = float(view[1] & 0xFFFF) / 65536.0f + glide[1][1];
    } else {
        // What the places' fractions add to the distance and angles SetCameraLookAt worked out from whole units
        double target[3], eye[3], exact_target[3], exact_eye[3];
        for (int i = 0; i < 3; ++i) {
            target[i] = int16_t(focus[i] >> 16) - (i == 1 ? frame.made.shake : 0);
            eye[i] = int16_t(view[i] >> 16);
            exact_target[i] = target[i] + double(focus[i] & 0xFFFF) / 65536 + glide[0][i];
            exact_eye[i] = eye[i] + double(view[i] & 0xFFFF) / 65536 + glide[1][i];
        }
        const LookAt whole = look_at(target, eye), exact = look_at(exact_target, exact_eye);
        pose[0] = float(exact.distance - whole.distance);
        pose[1] = half_turn(float(exact.yaw - whole.yaw));
        pose[2] = half_turn(float(exact.pitch - whole.pitch));
    }
    frame.scene_fraction_view = read_view_camera();
}

void FISceneCameraGlide(int track, const CameraGlide *glide, const int *value, int easing)
{
    using namespace frame_interpolation;
    // InterpolateSceneVectorSteady divides whole units, so a glide between whole places steps a unit in some frames
    // and none in others
    if (easing != 0 && easing < 4) {
        return;
    }
    float* const dropped = g_game_frames[g_building].scene_glide[track & 1];
    const double t = glide->time, n = glide->length;
    for (int i = 0; i < 3; ++i) {
        const double from = glide->from[i], to = glide->to[i];
        dropped[i] = float((from + (to - from) * t / n - value[i]) / 65536.0);
    }
}

void FICameraCut(void)
{
    frame_interpolation::g_camera_placed = true;
}

namespace {

// The commands set these at once and the glides move them on. The focus counts only when nothing is followed, the
// shift only when something is, the angles and distance only when looking from no place, the place when from one.
bool placed_elsewhere(const SceneCamera& before, const SceneCamera& now)
{
    const auto moved = [](const int32_t* a, const int32_t* b) { return !std::equal(a, a + 3, b); };
    if (before.follow != now.follow || before.usesPosition != now.usesPosition || before.roll != now.roll) {
        return true;
    }
    if (now.follow == 0 ? moved(before.focus, now.focus)
                        : moved(before.focusShift, now.focusShift) ||
                              (now.follow == 1 && before.followEntity != now.followEntity)) {
        return true;
    }
    return now.usesPosition ? moved(before.position, now.position)
                            : before.heading != now.heading || before.pitch != now.pitch ||
                                  before.distance != now.distance;
}

}  // namespace

void FISceneCameraCommand(void)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (frame.scene_camera_kept && placed_elsewhere(frame.scene_camera_before, g_sceneCamera)) {
        FICameraCut();
    }
    frame.scene_camera_before = g_sceneCamera;
    frame.scene_camera_kept = true;
}

void FICameraUpdate(void)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (!frame.camera_updated) {
        frame.camera_updated = true;
        frame.cameras[0] = read_view_camera();
        frame.update_mark = next_packet();
        frame.effect_update_mark = effect_queue_end();
    }
}

}  // extern "C"
