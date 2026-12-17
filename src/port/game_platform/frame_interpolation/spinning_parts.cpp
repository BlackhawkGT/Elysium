// The parts of a model that look the same after a whole fraction of a turn, found from how their animations loop
#include "game_platform/frame_interpolation/internal.h"

#include <atomic>

namespace frame_interpolation {

namespace {

const uint8_t* bytes(const void* at)
{
    return static_cast<const uint8_t*>(at);
}

// A turn as a vector along its axis, as long as its angle in 4096ths of a turn, the shorter way around
Vec3 turn_vector(const Quaternion& turn)
{
    const float side = turn.w < 0 ? -1.0f : 1.0f;
    const Vec3 along = Vec3{turn.x, turn.y, turn.z} * side;
    const float size = length(along), w = turn.w * side;
    if (size == 0) {
        return {};
    }
    const double angle =
        w > size ? 2 * portable_math::atan(size / w) : portable_math::kPi - 2 * portable_math::atan(w / size);
    return along * float(angle / portable_math::kGameAngleStep / size);
}

// As RotMatrix_gte turns a part, about z first, then y, then x
Quaternion pose_turn(const int16_t* angles)
{
    constexpr double kStep = portable_math::kGameAngleStep;
    return turn_about({1, 0, 0}, angles[0] * kStep) * turn_about({0, 1, 0}, angles[1] * kStep) *
           turn_about({0, 0, 1}, angles[2] * kStep);
}

struct Keyframes {
    const uint8_t* data_end;
    const AnimationFrame* keys;
    const uint32_t* poses;  // each pose is the root's place, then every joint's angles
    int joints;
};

// A joint's angles at a keyframe as DecodeModelPose and BlendModelPose make them, and the unit they are stored in.
// False when the data ends before them.
bool key_angles(const Keyframes& animation, int key, int joint, int16_t* angles, int& unit)
{
    const auto read = [&](uint8_t pose, int16_t* out) {
        const uint32_t* const word = animation.poses + pose * (animation.joints + 1) + joint + 1;
        if (pose >= 128 || bytes(word + 1) > animation.data_end) {
            return 0;
        }
        decode_corner(*word, 6 - int(*word >> 30), out);
        return 1 << (*word >> 30);
    };
    const AnimationFrame& frame = animation.keys[key];
    unit = read(frame.pose, angles);
    if (unit == 0 || (frame.status & 0x90) != 0x10) {
        return unit != 0;
    }
    const AnimationFrame* next = &frame + 1;
    while (bytes(next + 1) <= animation.data_end && next->pose == frame.pose) {
        ++next;
    }
    int16_t target[3];
    const int target_unit = bytes(next + 1) <= animation.data_end ? read(next->pose, target) : 0;
    if (target_unit == 0) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        angles[i] = int16_t(angles[i] + (((target[i] - angles[i]) * (frame.status & 15)) >> 4));
    }
    unit = std::max(unit, target_unit);
    return true;
}

void add_spinning_parts(const uint8_t* data, const uint8_t* end, const ActorPart* parts, int joints,
                    const uint32_t* pose_sets, uint32_t start, std::vector<SpinningPart>& found)
{
    const auto* const keys = reinterpret_cast<const AnimationFrame*>(data + start + 4);
    // STEP_ANIMATION_KEYFRAME goes back from the first keyframe with the top bit set, or stays on it at 0xFF
    int last = 0;
    for (;; ++last) {
        if (last > 255 || bytes(keys + last + 1) > end) {
            return;
        }
        if (keys[last].status & 0x80) {
            break;
        }
    }
    const int first = keys[last].status & 0x7F;
    // A single step only shows the part going back and forth
    if (keys[last].status == 0xFF || last - first < 2) {
        return;
    }
    const uint32_t* const pose_set = pose_sets + data[start];
    if (bytes(pose_set + 1) > end) {
        return;
    }
    const Keyframes animation{end, keys, reinterpret_cast<const uint32_t*>(data) + (*pose_set >> 2), joints};
    const size_t count = size_t(last - first + 1), width = size_t(joints);
    // Each joint's turn in the model at each keyframe, with its parents' turns in it as ApplyAnimatedModelTransform
    // multiplies them, and the largest unit among the angles that made it
    std::vector<Quaternion> turns(count * width, Quaternion{1, 0, 0, 0});
    std::vector<int> units(width, 1), key_units(width);
    for (size_t key = 0; key < count; ++key) {
        Quaternion* const turn = &turns[key * width];
        std::fill(key_units.begin(), key_units.end(), 1);
        for (int part = 0; part < joints; ++part) {
            const int joint = part == 0 ? 0 : parts[part].joint, parent = part == 0 ? 0 : parts[part].parent;
            if (part > 0 && (joint == 0 || joint >= joints || parent < 0 || parent >= joints)) {
                continue;
            }
            int16_t angles[3];
            int unit;
            if (!key_angles(animation, first + int(key), joint, angles, unit)) {
                return;
            }
            turn[joint] = part == 0 ? pose_turn(angles) : turn[parent] * pose_turn(angles);
            key_units[size_t(joint)] = part == 0 ? unit : std::max(key_units[size_t(parent)], unit);
            units[size_t(joint)] = std::max(units[size_t(joint)], key_units[size_t(joint)]);
        }
    }
    std::vector<Vec3> steps(count - 1);
    for (size_t joint = 0; joint < width; ++joint) {
        const auto turn = [&](size_t key) -> const Quaternion& { return turns[key * width + joint]; };
        Vec3 mean{};
        float largest = 0;
        for (size_t key = 0; key + 1 < count; ++key) {
            steps[key] = turn_vector(turned_back(turn(key)) * turn(key + 1));
            mean = mean + steps[key];
            largest = std::max(largest, length(steps[key]));
        }
        mean = mean * (1.0f / float(count - 1));
        // Two turns can't be told apart closer than the unit their angles are stored in
        float radius = float(units[joint]);
        for (const Vec3& step : steps) {
            radius = std::max(radius, length(step - mean));
        }
        const float size = length(mean);
        if (size <= radius) {
            continue;
        }
        const Vec3 axis = mean * (1 / size);
        const Quaternion jump = turned_back(turn(count - 1)) * turn(0);
        const float back = -dot(turn_vector(jump), axis);
        if (back <= largest) {
            continue;
        }
        // The fraction counts when it alone leaves a turn among the steps. Only one within the steps' reach of the
        // jump can, as two turns together turn at least the difference of their angles, and none finer than the unit.
        const float reach = length(turn_vector(jump)), spread = size + radius;
        const int coarsest = std::max(2, int(std::ceil(4096 / (reach + spread))));
        const int finest = reach > spread ? std::min(4096 / units[joint], int(std::floor(4096 / (reach - spread))))
                                          : 4096 / units[joint];
        int fitting = 0, fits = 0;
        for (int fraction = coarsest; fraction <= finest && fitting < 2; ++fraction) {
            const Vec3 left = turn_vector(jump * turn_about(axis, 2 * portable_math::kPi / fraction));
            if (length(left - mean) <= radius) {
                ++fitting;
                fits = fraction;
            }
        }
        if (fitting == 1) {
            found.push_back({int(joint), fits, axis});
        }
    }
}

std::map<std::tuple<const uint8_t*, const uint32_t*, const uint32_t*>, std::vector<SpinningPart>> g_spinning_parts;

std::atomic<bool> g_model_data_loaded = false;

}  // namespace

std::vector<SpinningPart> find_spinning_parts(const uint8_t* data, const uint8_t* end,
                                              const ModelResourceDescriptor& model, const uint32_t* pose_sets,
                                              const uint32_t* animations)
{
    std::vector<SpinningPart> found;
    const auto* const parts = reinterpret_cast<const ActorPart*>(data + model.hierarchyOffset);
    if (bytes(parts + 1) > end) {
        return found;
    }
    // AttachEntityModel takes the number of joints from the first part's second byte
    const int joints = uint8_t(parts[0].parent);
    if (bytes(parts + joints) > end) {
        return found;
    }
    // The table of animations ends where its first animation starts
    const uint8_t* table_end = end;
    for (const uint32_t* start = animations; bytes(start + 1) <= table_end; ++start) {
        // An unused number holds a start that isn't a multiple of 4, which SetPrimaryAnimationFrame traps
        if (*start == 0 || (*start & 3) != 0 || *start + 8 > size_t(end - data)) {
            continue;
        }
        if (data + *start > bytes(animations)) {
            table_end = std::min(table_end, data + *start);
        }
        add_spinning_parts(data, end, parts, joints, pose_sets, *start, found);
    }
    return found;
}

const std::vector<SpinningPart>& spinning_parts(const Actor& actor, const uint8_t* model_data)
{
    if (g_model_data_loaded.exchange(false)) {
        g_spinning_parts.clear();
    }
    const auto [kept, is_new] = g_spinning_parts.try_emplace({actor.model, actor.poses, actor.animations});
    if (is_new) {
        const uint8_t* const end = g_fileMemory + FILE_MEMORY_SIZE;
        const auto inside = [&](const void* at, size_t size) {
            return bytes(at) >= model_data && bytes(at) + size <= end;
        };
        if (model_data >= g_fileMemory && inside(actor.model, sizeof(ModelResourceDescriptor)) &&
            inside(actor.poses, 0) && inside(actor.animations, 0)) {
            const auto& model = *reinterpret_cast<const ModelResourceDescriptor*>(actor.model);
            kept->second = find_spinning_parts(model_data, end, model, actor.poses, actor.animations);
        }
    }
    return kept->second;
}

void model_data_loaded()
{
    g_model_data_loaded = true;
}

}  // namespace frame_interpolation
