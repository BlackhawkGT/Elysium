#include "game_platform/frame_interpolation/internal.h"
#include "game_platform/frame_interpolation/part_meshes.h"

#include <atomic>
#include <cstdlib>
#include <numeric>

namespace frame_interpolation {

namespace {

bool g_finds_shared_planes = false;

// A 128-bit whole number, since a plane's distance in the world passes 64 bits
struct Wide {
    uint64_t low = 0, high = 0;

    void add_times(int64_t a, int64_t b)
    {
        const uint64_t x = a < 0 ? 0 - uint64_t(a) : uint64_t(a), y = b < 0 ? 0 - uint64_t(b) : uint64_t(b);
        const uint64_t x0 = x & 0xFFFFFFFF, x1 = x >> 32, y0 = y & 0xFFFFFFFF, y1 = y >> 32;
        const uint64_t low_half = x0 * y0, first = x0 * y1, second = x1 * y0;
        const uint64_t middle = (low_half >> 32) + (first & 0xFFFFFFFF) + (second & 0xFFFFFFFF);
        uint64_t wide_low = middle << 32 | (low_half & 0xFFFFFFFF);
        uint64_t wide_high = x1 * y1 + (first >> 32) + (second >> 32) + (middle >> 32);
        if ((a < 0) != (b < 0)) {
            wide_low = ~wide_low + 1;
            wide_high = ~wide_high + (wide_low == 0 ? 1 : 0);
        }
        low += wide_low;
        high += wide_high + (low < wide_low ? 1 : 0);
    }

    int sign() const { return int64_t(high) < 0 ? -1 : (high | low) != 0 ? 1 : 0; }
    bool operator==(const Wide&) const = default;
};

using Flat = int64_t[3][2];

// Which side of the line from p to q the point r lies on
int side(const int64_t* p, const int64_t* q, const int64_t* r)
{
    Wide area;
    area.add_times(q[0] - p[0], r[1] - p[1]);
    area.add_times(p[1] - q[1], r[0] - p[0]);
    return area.sign();
}

// A triangle seen along the first axis that leaves it an area, which is the same axis for every triangle of its plane
void flatten(const int64_t (&corners)[3][3], Flat& flat)
{
    for (int along = 0; along < 3; ++along) {
        for (int k = 0; k < 3; ++k) {
            flat[k][0] = corners[k][along == 0 ? 1 : 0];
            flat[k][1] = corners[k][along == 2 ? 1 : 2];
        }
        if (side(flat[0], flat[1], flat[2]) != 0) {
            return;
        }
    }
}

// Whether two triangles in one plane cover some area in common, so sharing an edge or a corner doesn't count
bool overlap(const Flat& a, const Flat& b)
{
    const Flat* const both[2] = {&a, &b};
    for (int which = 0; which < 2; ++which) {
        const Flat& own = *both[which];
        const Flat& other = *both[which ^ 1];
        const int inside = side(own[0], own[1], own[2]);
        for (int edge = 0; edge < 3; ++edge) {
            const int64_t* const from = own[edge];
            const int64_t* const to = own[(edge + 1) % 3];
            if (side(from, to, other[0]) * inside <= 0 && side(from, to, other[1]) * inside <= 0 &&
                side(from, to, other[2]) * inside <= 0) {
                return false;
            }
        }
    }
    return true;
}

// What a part's turn and place give every plane of the part
struct PartPlanes {
    int32_t turn_of = -1;  // the model's first part that turns the same way, -1 for a turn that flattens the part
    int64_t determinant;
    int64_t place[3];  // the part's place as the planes' distances count it
};

bool same_path(const PartPath& a, const PartPath& b)
{
    if (!a.moves || !b.moves) {
        return a.moves == b.moves;
    }
    auto same_turn = [](const Quaternion& p, const Quaternion& q) {
        return p.w == q.w && p.x == q.x && p.y == q.y && p.z == q.z;
    };
    return a.turns == b.turns && a.frames == b.frames && same_turn(a.turn[0], b.turn[0]) &&
           same_turn(a.turn[1], b.turn[1]) && std::equal(&a.scale[0][0], &a.scale[0][0] + 6, &b.scale[0][0]) &&
           std::equal(&a.rounding[0][0], &a.rounding[0][0] + 18, &b.rounding[0][0]);
}

PartPlanes turn_planes(const GameFrame& frame, const ModelParts& model, size_t p)
{
    const Part& part = frame.parts[p];
    const int16_t* const t = part.turn;
    PartPlanes planes;
    int64_t cofactors[9];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int a = (i + 1) % 3, b = (i + 2) % 3, c = (j + 1) % 3, d = (j + 2) % 3;
            cofactors[3 * i + j] = int64_t(t[3 * a + c]) * t[3 * b + d] - int64_t(t[3 * a + d]) * t[3 * b + c];
        }
    }
    planes.determinant = t[0] * cofactors[0] + t[1] * cofactors[1] + t[2] * cofactors[2];
    for (int i = 0; i < 3; ++i) {
        planes.place[i] =
            4096 * (cofactors[i] * part.place[0] + cofactors[3 + i] * part.place[1] + cofactors[6 + i] * part.place[2]);
    }
    for (size_t q = model.first_part; planes.determinant != 0 && q <= p; ++q) {
        const Part& other = frame.parts[q];
        if (std::equal(t, t + 9, other.turn) && same_path(part.path, other.path)) {
            planes.turn_of = int32_t(q);
            break;
        }
    }
    return planes;
}

// One of a polygon's triangles. Its plane is the direction it faces in its part's own units, in lowest terms, and
// its distance in the world; planes of parts that turn the same way are the same plane when both are equal.
struct Triangle {
    uint32_t in_model;  // twice the polygon's number in the model, plus 1 for a four-cornered one's second half
    int32_t part;       // or for a map piece, whose corners are in the world already, -1 minus its kept number
    int32_t turn_of;
    uint32_t place_of;    // for a map piece's, the first kept piece at the same place
    uint32_t corners[3];  // among the model's corners
    int64_t facing[3];
    Wide distance;
    uint64_t hash;
    int32_t before;  // the triangle before it in the same cell of hashes, -1 for none
    uint32_t set;    // a triangle of its set nearer the set's first, itself for the first
    Flat flat;
    int64_t low[2], high[2];  // the box around it seen along its plane
};

// The corners and triangles of the model or the map being looked at
std::vector<std::array<int16_t, 3>> g_corners;
std::vector<Triangle> g_triangles;

uint32_t set_of(uint32_t i)
{
    while (g_triangles[i].set != i) {
        i = g_triangles[i].set = g_triangles[g_triangles[i].set].set;
    }
    return i;
}

// In the world the plane's distance is the facing times a corner, times the turn's determinant, plus the facing times
// the part's place
void add_triangle(uint32_t in_model, int32_t part, const PartPlanes& planes, uint32_t a, uint32_t b, uint32_t c,
                  uint32_t place_of = 0)
{
    Triangle triangle{in_model, part, planes.turn_of, place_of, {a, b, c}};
    const int16_t* const at[3] = {g_corners[a].data(), g_corners[b].data(), g_corners[c].data()};
    uint64_t common = 0;
    for (int i = 0; i < 3; ++i) {
        const int j = (i + 1) % 3, k = (i + 2) % 3;
        triangle.facing[i] = (int64_t(at[1][j]) - at[0][j]) * (int64_t(at[2][k]) - at[0][k]) -
                             (int64_t(at[1][k]) - at[0][k]) * (int64_t(at[2][j]) - at[0][j]);
        common = std::gcd(common, uint64_t(std::abs(triangle.facing[i])));
    }
    if (common == 0) {
        return;
    }
    int64_t own_distance = 0;
    triangle.hash = uint64_t(planes.turn_of);
    for (int i = 0; i < 3; ++i) {
        triangle.facing[i] /= int64_t(common);
        own_distance += triangle.facing[i] * at[0][i];
        triangle.distance.add_times(triangle.facing[i], planes.place[i]);
        triangle.hash = (triangle.hash ^ uint64_t(triangle.facing[i])) * 0x9E3779B97F4A7C15u;
    }
    triangle.distance.add_times(planes.determinant, own_distance);
    triangle.hash = (triangle.hash ^ triangle.distance.low) * 0x9E3779B97F4A7C15u;
    triangle.hash = (triangle.hash ^ triangle.distance.high) * 0x9E3779B97F4A7C15u;
    triangle.set = uint32_t(g_triangles.size());
    g_triangles.push_back(triangle);
}

// The corners in the world, the turn times the corner plus 4096 times the place, seen along the plane
void find_flat(const GameFrame& frame, Triangle& triangle)
{
    int64_t in_world[3][3];
    for (int k = 0; k < 3; ++k) {
        const int16_t* const corner = g_corners[triangle.corners[k]].data();
        for (int axis = 0; axis < 3; ++axis) {
            if (triangle.part < 0) {
                in_world[k][axis] = corner[axis];
                continue;
            }
            const Part& part = frame.parts[size_t(triangle.part)];
            const int16_t* const row = part.turn + 3 * axis;
            in_world[k][axis] = int64_t(row[0]) * corner[0] + int64_t(row[1]) * corner[1] +
                                int64_t(row[2]) * corner[2] + 4096 * int64_t(part.place[axis]);
        }
    }
    flatten(in_world, triangle.flat);
    for (int axis = 0; axis < 2; ++axis) {
        const auto [low, high] = std::minmax({triangle.flat[0][axis], triangle.flat[1][axis], triangle.flat[2][axis]});
        triangle.low[axis] = low;
        triangle.high[axis] = high;
    }
}

// Whether two triangles in one plane can show together. A map piece's plainer and more detailed meshes lie at one
// place and are never drawn together.
bool drawn_together(const Triangle& a, const Triangle& b)
{
    return a.part >= 0 || a.part == b.part || a.place_of != b.place_of;
}

// Joins the sets of the listed triangles that lie in one plane and overlap
void join_overlapping(const GameFrame& frame, std::vector<uint32_t>& together)
{
    const auto hash_of = [&](size_t at) { return g_triangles[together[at]].hash; };
    std::sort(together.begin(), together.end(),
              [](uint32_t a, uint32_t b) { return g_triangles[a].hash < g_triangles[b].hash; });
    for (size_t from = 0, to = 0; from < together.size(); from = to) {
        for (to = from + 1; to < together.size() && hash_of(to) == hash_of(from);) {
            ++to;
        }
        if (to - from < 2) {
            continue;
        }
        for (size_t k = from; k < to; ++k) {
            find_flat(frame, g_triangles[together[k]]);
        }
        // Sorted by where its box starts, a triangle meets only those starting before its box ends, so a floor of
        // many triangles stays cheap
        std::sort(together.begin() + ptrdiff_t(from), together.begin() + ptrdiff_t(to),
                  [](uint32_t a, uint32_t b) { return g_triangles[a].low[0] < g_triangles[b].low[0]; });
        for (size_t a = from; a < to; ++a) {
            const Triangle& triangle = g_triangles[together[a]];
            for (size_t b = a + 1; b < to && g_triangles[together[b]].low[0] < triangle.high[0]; ++b) {
                const Triangle& other = g_triangles[together[b]];
                const uint32_t set = set_of(together[a]), other_set = set_of(together[b]);
                if (set != other_set && other.turn_of == triangle.turn_of && other.distance == triangle.distance &&
                    std::equal(other.facing, other.facing + 3, triangle.facing) &&
                    triangle.low[1] < other.high[1] && other.low[1] < triangle.high[1] &&
                    drawn_together(triangle, other) && overlap(triangle.flat, other.flat)) {
                    g_triangles[std::max(set, other_set)].set = std::min(set, other_set);
                }
            }
        }
    }
}

// Gives each set of more than one triangle a number, written at each triangle's place from `first` on
void number_sets(std::vector<uint16_t>& planes, size_t first, uint32_t& next_number)
{
    static std::vector<uint16_t> numbers;
    numbers.assign(g_triangles.size(), 0);
    for (uint32_t i = 0; i < g_triangles.size(); ++i) {
        const uint32_t set = set_of(i);
        if (set != i && numbers[set] == 0 && next_number < 0xFFFF) {
            numbers[set] = uint16_t(next_number++);
        }
    }
    for (uint32_t i = 0; i < g_triangles.size(); ++i) {
        planes[first + g_triangles[i].in_model] = numbers[set_of(i)];
    }
}

void number_shared_planes(GameFrame& frame, uint32_t polygons, uint32_t& next_number)
{
    static std::vector<int32_t> last_with_hash;
    static std::vector<uint32_t> together;
    const size_t first = frame.shared_planes.size();
    frame.shared_planes.resize(first + 2 * polygons, 0);
    size_t cells = 16;
    while (cells < 2 * g_triangles.size()) {
        cells *= 2;
    }
    last_with_hash.assign(cells, -1);
    for (uint32_t i = 0; i < g_triangles.size(); ++i) {
        int32_t& last = last_with_hash[size_t(g_triangles[i].hash >> 32) & (cells - 1)];
        g_triangles[i].before = last;
        last = int32_t(i);
    }
    for (const int32_t last : last_with_hash) {
        if (last < 0 || g_triangles[size_t(last)].before < 0) {
            continue;
        }
        together.clear();
        for (int32_t j = last; j >= 0; j = g_triangles[size_t(j)].before) {
            together.push_back(uint32_t(j));
        }
        join_overlapping(frame, together);
    }
    number_sets(frame.shared_planes, first, next_number);
}

// A map piece's mesh as it was drawn
struct KeptPiece {
    const uint32_t* strips;
    const uint32_t* defs;
    uint32_t group_flags;
    uint8_t groups;
    uint32_t first_polygon, polygons;  // in the kept planes
};

// The map's pieces don't move, so their triangles and planes are kept while the area and its data stay
struct KeptMap {
    unsigned area = ~0u;
    std::vector<KeptPiece> pieces;
    std::unordered_multimap<uint64_t, uint32_t> at_place;  // the pieces by their place and scale
    std::vector<std::array<int16_t, 3>> corners;
    std::vector<Triangle> triangles;
    std::unordered_map<uint64_t, std::vector<uint32_t>> with_hash;  // the triangles by their plane's hash
    std::vector<uint16_t> planes;  // each polygon's two numbers
    uint32_t numbers = 0;          // how many numbers the planes use
};
KeptMap g_map;
std::atomic<bool> g_map_data_loaded = false;

// The kept piece a map draw shows, added with its triangles if it is new. `changed` takes the hashes it adds to.
uint32_t kept_piece(const MapDraw& draw, std::vector<uint64_t>& changed)
{
    const uint64_t place = uint64_t(uint16_t(draw.origin[0])) | uint64_t(uint16_t(draw.origin[1])) << 16 |
                           uint64_t(uint16_t(draw.origin[2])) << 32 | uint64_t(uint32_t(draw.shift)) << 48;
    const uint32_t index = uint32_t(g_map.pieces.size());
    uint32_t first_there = index;
    const auto there = g_map.at_place.equal_range(place);
    for (auto at = there.first; at != there.second; ++at) {
        const KeptPiece& piece = g_map.pieces[at->second];
        first_there = std::min(first_there, at->second);
        if (piece.strips == draw.strips && piece.defs == draw.defs && piece.group_flags == draw.group_flags &&
            piece.groups == draw.groups) {
            return at->second;
        }
    }
    const size_t first_corner = g_corners.size(), first_triangle = g_triangles.size();
    piece_corners(draw, g_corners);
    const PartPlanes in_world{0, 1, {0, 0, 0}};
    for (uint32_t n = uint32_t(first_corner); n < g_corners.size(); n += 4) {
        add_triangle(n / 2, -1 - int32_t(index), in_world, n, n + 1, n + 2, first_there);
        add_triangle(n / 2 + 1, -1 - int32_t(index), in_world, n + 1, n + 3, n + 2, first_there);
    }
    for (size_t i = first_triangle; i < g_triangles.size(); ++i) {
        g_map.with_hash[g_triangles[i].hash].push_back(uint32_t(i));
        changed.push_back(g_triangles[i].hash);
    }
    g_map.pieces.push_back({draw.strips, draw.defs, draw.group_flags, draw.groups, uint32_t(first_corner / 4),
                            uint32_t((g_corners.size() - first_corner) / 4)});
    g_map.at_place.emplace(place, index);
    return index;
}

// Adds the numbers of the frame's map pieces to its shared planes, and returns how many numbers they use
uint32_t find_map_planes(GameFrame& frame)
{
    static std::vector<uint64_t> changed;
    static std::vector<uint32_t> drawn;
    static std::vector<const MapDraw*> cameras;
    if (frame.area != g_map.area || g_map_data_loaded.exchange(false)) {
        g_map = KeptMap{};
        g_map.area = frame.area;
    }
    changed.clear();
    drawn.clear();
    std::swap(g_corners, g_map.corners);
    std::swap(g_triangles, g_map.triangles);
    // A ground tile is one face, so only the map's pieces have such triangles
    for (const MapDraw& draw : frame.map) {
        drawn.push_back(draw.kind & MAP_DRAW_TILE ? 0 : kept_piece(draw, changed));
    }
    if (!changed.empty()) {
        std::sort(changed.begin(), changed.end());
        changed.erase(std::unique(changed.begin(), changed.end()), changed.end());
        for (const uint64_t hash : changed) {
            join_overlapping(frame, g_map.with_hash[hash]);
        }
        g_map.planes.assign(g_corners.size() / 2, 0);
        uint32_t next_number = 1;
        number_sets(g_map.planes, 0, next_number);
        g_map.numbers = next_number - 1;
    }
    std::swap(g_corners, g_map.corners);
    std::swap(g_triangles, g_map.triangles);
    // Pieces drawn with different cameras move apart between frames, so each camera has its own numbers
    cameras.clear();
    for (size_t i = 0; i < frame.map.size(); ++i) {
        MapDraw& draw = frame.map[i];
        if (draw.kind & MAP_DRAW_TILE) {
            continue;
        }
        size_t camera = 0;
        while (camera < cameras.size() && (std::memcmp(cameras[camera]->turn, draw.turn, sizeof(draw.turn)) != 0 ||
                                           std::memcmp(cameras[camera]->place, draw.place, sizeof(draw.place)) != 0)) {
            ++camera;
        }
        if (camera == cameras.size()) {
            cameras.push_back(&draw);
        }
        const KeptPiece& piece = g_map.pieces[drawn[i]];
        const size_t added = camera * g_map.numbers;
        draw.first_polygon = frame.shared_planes.size() / 2;
        for (uint32_t k = 0; k < 2 * piece.polygons; ++k) {
            const size_t number = g_map.planes[2 * piece.first_polygon + k];
            frame.shared_planes.push_back(number == 0 || number + added >= 0xFFFF ? 0 : uint16_t(number + added));
        }
    }
    return uint32_t(std::min<size_t>(cameras.size() * g_map.numbers, 0xFFFF));
}

}  // namespace

void set_shared_planes(bool on)
{
    g_finds_shared_planes = on;
}

void map_data_loaded()
{
    g_map_data_loaded = true;
}

void find_shared_planes(GameFrame& frame)
{
    frame.shared_planes.clear();
    if (!g_finds_shared_planes) {
        return;
    }
    uint32_t next_number = find_map_planes(frame) + 1;
    for (ModelParts& model : frame.model_parts) {
        model.first_polygon = frame.shared_planes.size() / 2;
        g_corners.clear();
        g_triangles.clear();
        uint32_t in_model = 0;
        for (size_t p = model.first_part; p < model.first_part + model.part_count; ++p) {
            const Part& part = frame.parts[p];
            const PartPlanes planes = turn_planes(frame, model, p);
            const int shift = corner_shift(part);
            const uint32_t* const words = corner_words(part);
            // Which of the part's own corners each place in the game's list holds, -1 for another part's, which bends
            // with its joint
            int own[kListSize];
            const size_t first_corner = g_corners.size();
            const size_t count = std::min<size_t>((part.corners + 2) / 3 * 3, kListSize);
            g_corners.resize(first_corner + count);
            for (size_t n = 0; n < kListSize; ++n) {
                own[n] = n < count ? int(n) : -1;
                if (n < count) {
                    decode_corner(words[n], shift, g_corners[first_corner + n].data());
                }
            }
            if (part.shares_corners()) {
                for_shared_corners(
                    part, frame.colors.data() + part.colors, std::min<uint32_t>(part.corners, kListSize),
                    [&](uint32_t n, int shared) { own[shared] = own[n]; },
                    [&](uint32_t n, int shared) { own[n] = own[shared]; });
            }
            auto add = [&](uint32_t a, uint32_t b, uint32_t c, uint32_t half) {
                if (planes.turn_of >= 0 && own[a] >= 0 && own[b] >= 0 && own[c] >= 0) {
                    const uint32_t first = uint32_t(first_corner);
                    add_triangle(in_model + half, int32_t(p), planes, first + uint32_t(own[a]),
                                 first + uint32_t(own[b]), first + uint32_t(own[c]));
                }
            };
            for_each_polygon(part, [&](const MeshPolygon&, const uint32_t* index, int count) {
                add(index[0], index[1], index[2], 0);
                if (count == 4) {
                    add(index[1], index[3], index[2], 1);
                }
                in_model += 2;
            });
        }
        number_shared_planes(frame, in_model / 2, next_number);
    }
}

}  // namespace frame_interpolation
