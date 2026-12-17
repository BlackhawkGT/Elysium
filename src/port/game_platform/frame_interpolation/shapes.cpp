#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

// The chip's projection (RTPS) in floats. A corner nearer than half the projection distance is put on the screen as if
// it were there, one behind the camera at twice its sideways place. With `whole` it gives the chip's whole pixels.
ScreenPoint perspective(const Vertex& point, const Camera& camera, float& depth, bool whole)
{
    depth = perspective_depth(point.z, camera);
    if (whole) {
        uint32_t screen;
        ProjectScreenPoint(frame_interpolation::whole(point.x), frame_interpolation::whole(point.y),
                           frame_interpolation::whole(point.z), camera.h, camera.center_x, camera.center_y, &screen);
        return {float(int16_t(screen)), float(int16_t(screen >> 16))};
    }
    const float h = float(camera.h), center_x = float(camera.center_x), center_y = float(camera.center_y);
    if (point.z >= float(camera.near_z)) {
        return {point.x * h / point.z + center_x, point.y * h / point.z + center_y};
    }
    if (point.z <= 0) {
        return {point.x + point.x + center_x, point.y + point.y + center_y};
    }
    const float scale = point.z / float(camera.near_z);
    const float scaled_y = point.y * scale, scaled_x = point.x * scale;
    return {scaled_x * h / point.z + center_x, h * scaled_y / point.z + center_y};
}


int16_t clamp16(int64_t value)
{
    return int16_t(std::clamp<int64_t>(value, -0x8000, 0x7FFF));
}

int32_t add_wrapping(int32_t a, int32_t b)
{
    return int32_t(uint32_t(a) + uint32_t(b));
}

View gte_view(const int16_t* turn, const int32_t* place, bool exact)
{
    View view{};
    view.exact = exact;
    for (int i = 0; i < 9; ++i) {
        view.whole_turn[i] = turn[i];
        view.turn[i] = float(turn[i]) / 4096.0f;
    }
    for (int i = 0; i < 3; ++i) {
        view.whole_place[i] = place[i];
        view.place[i] = float(place[i]);
    }
    return view;
}

// One value of the PS1 library's MulMatrix0 before its shift, worked out without the game's geometry chip, so its
// state stays the game's
int64_t multiplied_turn_value(const int16_t* row, const int16_t* right, int column)
{
    return int64_t(row[0]) * right[column] + int64_t(row[1]) * right[3 + column] + int64_t(row[2]) * right[6 + column];
}

// The PS1 library's MulMatrix0, whose results stop at 16 bits
View part_view(const Camera& camera, const Part& part, bool exact)
{
    View view{};
    view.exact = exact;
    for (int i = 0; i < 3; ++i) {
        const int16_t* row = camera.turn + 3 * i;
        for (int j = 0; j < 3; ++j) {
            const int64_t whole = multiplied_turn_value(row, part.turn, j);
            view.whole_turn[3 * i + j] = clamp16(whole >> 12);
            view.turn[3 * i + j] = float(double(whole) / (4096.0 * 4096.0));
        }
        const int64_t whole =
            int64_t(row[0]) * part.place[0] + int64_t(row[1]) * part.place[1] + int64_t(row[2]) * part.place[2];
        view.whole_place[i] = add_wrapping(int32_t(whole >> 12), camera.place[i]);
        view.place[i] = float(double(whole) / 4096.0 + camera.place[i]);
    }
    return view;
}

float in_view_along(const View& view, const int16_t* corner, int axis)
{
    if (view.exact) {
        const int16_t* row = view.whole_turn + 3 * axis;
        const int64_t sum = int64_t(row[0]) * corner[0] + int64_t(row[1]) * corner[1] + int64_t(row[2]) * corner[2];
        return float(add_wrapping(int32_t(sum >> 12), view.whole_place[axis]));
    }
    const float* row = view.turn + 3 * axis;
    return row[0] * corner[0] + row[1] * corner[1] + row[2] * corner[2] + view.place[axis];
}

void in_view(const View& view, const int16_t* corner, Vertex& place)
{
    place = {in_view_along(view, corner, 0), in_view_along(view, corner, 1), in_view_along(view, corner, 2)};
}

// Three 10-bit numbers, scaled by the mesh's header
void decode_corner(uint32_t word, int shift, int16_t* corner)
{
    shift &= 31;
    corner[0] = int16_t(int(int16_t(uint16_t(word << 6))) >> shift);
    corner[1] = int16_t(int(int16_t(uint16_t(word >> 4))) >> shift);
    corner[2] = int16_t(int(int16_t(uint16_t(word >> 14))) >> shift);
}

// Cut toward 0 to a whole number. A NaN or a number past the range gives the lowest one, so such an area faces away.
int32_t to_int(double value)
{
    return value >= 2147483648.0 || value < -2147483648.0 || std::isnan(value) ? INT32_MIN : int32_t(value);
}

// The geometry chip's depth cue (DPCS), which moves the color toward the far color by weight / 4096
uint32_t depth_cue(uint32_t color, const uint8_t* far, int weight)
{
    uint32_t result = 0;
    for (int c = 0; c < 3; ++c) {
        const int channel = int((color >> (8 * c)) & 0xFF);
        const int moved = channel + ((int(far[c]) - channel) * weight >> 12);
        result |= uint32_t(std::clamp(moved, 0, 255)) << (8 * c);
    }
    return result;
}

Shape& new_shape(std::vector<Shape>& shapes, int place, int item, uint32_t length)
{
    Shape& shape = shapes.emplace_back();
    shape.place = place;
    shape.item = item;
    shape.length = length;
    setlen(shape.packet, length);
    return shape;
}

void float_corners(Shape& shape, bool exact, std::span<const GtePoint> corners)
{
    if (exact || g_chipCorners) {
        return;
    }
    const uint32_t code = shape.packet[1] >> 24;
    const bool polygon = code < kLine;
    if (polygon) {
        shape.left_out = int8_t(TrianglesLeftOut(shape.packet + 2, corners.size(), layout_of(code).stride));
    }
    shape.floats = true;
    size_t i = 0;
    for (const GtePoint& corner : corners) {
        shape.x[i] = corner.x;
        shape.y[i] = corner.y;
        shape.distance[i] = polygon ? float(corner.depth) : 0;
        ++i;
    }
}

void add_trail_piece(std::vector<Shape>& shapes, int place, int item, bool exact, bool middle_first,
                     const GtePoint& corner, const GtePoint& middle, uint32_t color, const GtePoint& next_corner,
                     const GtePoint& next_middle, uint32_t next_color)
{
    const GtePoint points[4] = {middle_first ? middle : corner, middle_first ? corner : middle,
                                 middle_first ? next_middle : next_corner, middle_first ? next_corner : next_middle};
    const uint32_t black = (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
    const uint32_t colors[4] = {middle_first ? color : black, middle_first ? black : color,
                                middle_first ? next_color : black, middle_first ? black : next_color};
    Shape& shape = new_shape(shapes, place, item, 8);
    for (int i = 0; i < 4; ++i) {
        shape.packet[1 + 2 * i] = colors[i];
        shape.packet[2 + 2 * i] = points[i].screen;
    }
    float_corners(shape, exact, points);
}

// The shorter way around a turn of 64 steps
float around(float a, float b, float t)
{
    float way = std::fmod(b - a, 64.0f);
    if (way > 32) {
        way -= 64;
    } else if (way < -32) {
        way += 64;
    }
    return a + way * t;
}

// The sine and cosine (4096 for 1) at a step of 64 a turn, as the game's table has them at whole steps
float sine_at(float step)
{
    return 4096.0f * portable_math::sin(step * float(portable_math::kTableAngleStep));
}

float cosine_at(float step)
{
    return 4096.0f * portable_math::cos(step * float(portable_math::kTableAngleStep));
}

bool g_round_rings = true;

// The geometry chip's turn of a point in front of the camera (RT, with the PS1 library's ApplyMatrix)
void gte_point(const View& view, const int16_t* point, int32_t* out)
{
    for (int i = 0; i < 3; ++i) {
        const int16_t* row = view.whole_turn + 3 * i;
        const int64_t sum = int64_t(row[0]) * point[0] + int64_t(row[1]) * point[1] + int64_t(row[2]) * point[2];
        out[i] = add_wrapping(int32_t(sum >> 12), view.whole_place[i]);
    }
}

GtePoint gte_project(const Camera& camera, const int32_t* point)
{
    GtePoint out{};
    ProjectScreenPoint(point[0], point[1], point[2], camera.h, camera.center_x, camera.center_y, &out.screen);
    float distance;
    const ScreenPoint at = perspective({float(point[0]), float(point[1]), float(point[2])}, camera, distance, false);
    out.x = at.x;
    out.y = at.y;
    // The chip's distance register stops at 0xFFFF
    out.depth = distance == 0 ? 0 : std::min(point[2], 0xFFFF);
    UseGteCorner(&out.x, &out.y, out.screen);
    return out;
}

// Where the chip puts a point in front of the camera on the screen, in floats.
ScreenPoint gte_screen(const Camera& camera, const float* point)
{
    const float scale = gte_scale(float(camera.h), point[2]);
    return {point[0] * scale + float(camera.center_x), point[1] * scale + float(camera.center_y)};
}

int render_width(const View& view, const Camera& camera, const int16_t* point, int width, int farthest,
                 GtePoint& at, int16_t* depth)
{
    const int shift = camera.map_scale_shift;
    const int16_t scaled[3] = {int16_t(point[0] << shift), int16_t(point[1] << shift), int16_t(point[2] << shift)};
    int32_t in_front[3];
    gte_point(view, scaled, in_front);
    at = gte_project(camera, in_front);
    const uint32_t screen = at.screen;
    if (in_front[2] > farthest || in_front[2] < kNearestDepth || !on_screen(screen)) {
        return 0;
    }
    // Measured again from the point's place cut to 16 bits, with no turn
    const int16_t x = int16_t(in_front[0]), y = int16_t(in_front[1]), z = int16_t(in_front[2]);
    uint32_t middle, side;
    ProjectScreenPoint(x, y, z, camera.h, camera.center_x, camera.center_y, &middle);
    ProjectScreenPoint(int16_t(x + width), y, z, camera.h, camera.center_x, camera.center_y, &side);
    if (depth) {
        *depth = int16_t(in_front[2] >> 2);
    }
    return std::abs(int16_t(side) - int16_t(middle)) << shift;
}

// A view rounded to the chip's whole numbers, with its turn in 4096ths and its place in whole units
View whole_view(const View& view)
{
    View out = view;
    out.exact = true;
    for (int i = 0; i < 9; ++i) {
        out.whole_turn[i] = clamp16(std::lround(double(view.turn[i]) * 4096.0));
    }
    for (int i = 0; i < 3; ++i) {
        out.whole_place[i] = int32_t(std::lround(double(view.place[i])));
    }
    return out;
}

// A quarter of the last 3 distances' average, the place in the 3D ordering table, as the chip's AVSZ3 works it out
int average_three(const GteLastPoints& chip)
{
    return int((int64_t(g_geometry.zsf3) * (chip.depths[1] + chip.depths[2] + chip.depths[3])) >> 12);
}

namespace {

// MAC1 to MAC3 keep a sum in 44 bits after each multiplied value is added
int64_t mac44(int64_t sum)
{
    return int64_t(uint64_t(sum) << 20) >> 20;
}

// As the chip's RT works it out
void gte_rotate(const MATRIX& matrix, const int32_t* vector, int shift, int32_t* out)
{
    for (int i = 0; i < 3; ++i) {
        int64_t sum = 0;
        for (int j = 0; j < 3; ++j) {
            sum = mac44(sum + int64_t(matrix.rotation[i][j]) * vector[j]);
        }
        out[i] = int32_t(sum >> shift);
    }
}

// As the chip's GPF works it out for RotMatrixZYX_gte
void gte_multiply(int16_t factor, const int16_t* values, int16_t* out)
{
    for (int i = 0; i < 3; ++i) {
        out[i] = int16_t(std::clamp(int32_t(mac44(int64_t(factor) * values[i]) >> 12), -0x8000, 0x7FFF));
    }
}

// From the PS1 library's table, with angles in 4096ths of a turn
void sine_and_cosine(int angle, int16_t& sine, int16_t& cosine)
{
    const int index = (angle < 0 ? -angle : angle) & 0xFFF;
    sine = int16_t(angle < 0 ? -rcossin_tbl[index * 2] : rcossin_tbl[index * 2]);
    cosine = rcossin_tbl[index * 2 + 1];
}

}  // namespace

void apply_matrix(const MATRIX& matrix, const int16_t* vector, int32_t* out)
{
    const int32_t in[3] = {vector[0], vector[1], vector[2]};
    gte_rotate(matrix, in, 12, out);
}

void apply_matrix_lv(const MATRIX& matrix, const int32_t* vector, int32_t* out)
{
    int32_t high[3], low[3], high_part[3], low_part[3];
    for (int i = 0; i < 3; ++i) {
        const int32_t value = vector[i];
        const int32_t magnitude = value < 0 ? int32_t(0u - uint32_t(value)) : value;
        high[i] = int16_t(value < 0 ? -(magnitude >> 15) : magnitude >> 15);
        low[i] = int16_t(value < 0 ? -(magnitude & 0x7FFF) : magnitude & 0x7FFF);
    }
    gte_rotate(matrix, high, 0, high_part);
    gte_rotate(matrix, low, 12, low_part);
    for (int i = 0; i < 3; ++i) {
        out[i] = int32_t((uint32_t(high_part[i]) << 3) + uint32_t(low_part[i]));
    }
}

void rot_matrix_zyx(const int16_t* angles, MATRIX& matrix)
{
    int16_t sx, cx, sy, cy, sz, cz;
    sine_and_cosine(angles[2], sz, cz);
    sine_and_cosine(angles[1], sy, cy);
    sine_and_cosine(angles[0], sx, cx);
    int16_t values[3] = {sy, sz, cz}, by_cosine_x[3], by_sine_x[3], by_cosine_z[3], by_sine_z[3];
    gte_multiply(cx, values, by_cosine_x);
    gte_multiply(sx, values, by_sine_x);
    values[0] = cy;
    values[1] = by_sine_x[0];
    values[2] = by_cosine_x[0];
    gte_multiply(cz, values, by_cosine_z);
    gte_multiply(sz, values, by_sine_z);
    matrix.rotation[0][0] = by_cosine_z[0];
    matrix.rotation[0][1] = int16_t(by_cosine_z[1] - by_cosine_x[1]);
    matrix.rotation[0][2] = int16_t(by_cosine_z[2] + by_sine_x[1]);
    matrix.rotation[1][0] = by_sine_z[0];
    matrix.rotation[1][1] = int16_t(by_sine_z[1] + by_cosine_x[2]);
    matrix.rotation[1][2] = int16_t(by_sine_z[2] - by_sine_x[2]);
    matrix.rotation[2][0] = int16_t(-sy);
    matrix.rotation[2][1] = int16_t(cy * sx >> 12);
    matrix.rotation[2][2] = int16_t(cy * cx >> 12);
}

// As the effects work them out, with the PS1 library's MulMatrix0 and ApplyMatrix
View object_in_view(const View& view, MATRIX object, const int16_t* place)
{
    MATRIX camera{};
    std::memcpy(camera.rotation, view.whole_turn, sizeof(camera.rotation));
    std::memcpy(camera.translation, view.whole_place, sizeof(camera.translation));
    int16_t turn[9];
    for (int i = 0; i < 9; ++i) {
        turn[i] = clamp16(multiplied_turn_value(view.whole_turn + i / 3 * 3, &object.rotation[0][0], i % 3) >> 12);
    }
    std::memcpy(object.rotation, turn, sizeof(turn));
    int32_t moved[3];
    apply_matrix(camera, place, moved);
    object.translation[0] = add_wrapping(moved[0], view.whole_place[0]);
    object.translation[1] = add_wrapping(moved[1], view.whole_place[1]);
    object.translation[2] = add_wrapping(moved[2], view.whole_place[2]);
    return gte_view(&object.rotation[0][0], object.translation, true);
}

View turned_in_view(const View& view, const int16_t* angles, const int16_t* place)
{
    MATRIX turn{};
    rot_matrix_zyx(angles, turn);
    return object_in_view(view, turn, place);
}

// Which of the frame's two cameras an effect drawn with `camera` used, -1 for neither
static int role_drawn_with(const GameFrame& frame, const Camera& camera, const uint8_t* first)
{
    const int role = packet_role(frame, first);
    return same_camera(camera, frame.cameras[role])       ? role
           : same_camera(camera, frame.cameras[1 - role]) ? 1 - role
                                                          : -1;
}

// The frame's camera for an effect drawn with one of its game frame's cameras, rounded to the chip's numbers
View frame_view(const GameFrame& frame, const Camera& camera, const uint8_t* first, View view)
{
    const int drawn_with = role_drawn_with(frame, camera, first);
    if (drawn_with >= 0 && g_frames[drawn_with].moves) {
        View smooth{};
        std::memcpy(smooth.turn, g_frames[drawn_with].turn, sizeof(smooth.turn));
        std::memcpy(smooth.place, g_frames[drawn_with].models_place, sizeof(smooth.place));
        view = whole_view(smooth);
    }
    return view;
}

// The frame's camera while frames go between game frames and `camera` moves, else `camera`
void frame_camera_of(const GameFrame& frame, const Camera& camera, const uint8_t* first, bool moving, float* turn,
                       float* place)
{
    game_turn(camera.turn, turn);
    store(to_vec(camera.place), place);
    if (!moving) {
        return;
    }
    const int drawn_with = role_drawn_with(frame, camera, first);
    if (drawn_with >= 0 && g_frames[drawn_with].moves) {
        std::memcpy(turn, g_frames[drawn_with].turn, 9 * sizeof(float));
        std::memcpy(place, g_frames[drawn_with].models_place, 3 * sizeof(float));
    }
}

int go_between(int from, int to)
{
    return int(std::lround(float(from) + float(to - from) * g_progress));
}

uint32_t color_between(uint32_t from, uint32_t to)
{
    uint32_t color = 0;
    for (int byte = 0; byte < 24; byte += 8) {
        color |= uint32_t(go_between(int((from >> byte) & 0xFF), int((to >> byte) & 0xFF))) << byte;
    }
    return color;
}

// Between a 64-step table's steps, on the straight line between its values
float table_at(const int16_t* table, double angle)
{
    const double whole = std::floor(angle);
    const int at = int(whole) & 63;
    return float(table[at]) + float(table[(at + 1) & 63] - table[at]) * float(angle - whole);
}

// The game's table of sines and cosines (4096 for 1), read between its whole steps on the straight line between them
float table_at(float angle, int cosine)
{
    const float whole = std::floor(angle);
    const int at = int(whole) & 0xFFF;
    const float from = rcossin_tbl[at * 2 + cosine], to = rcossin_tbl[((at + 1) & 0xFFF) * 2 + cosine];
    return from + (to - from) * (angle - whole);
}

// `g_progress` of the way, the shorter way around
int16_t angle_between(int16_t from, int16_t to)
{
    return int16_t(std::lround(around(float(from) / 64, float(to) / 64, g_progress) * 64));
}

uint32_t next_seed(uint32_t seed)
{
    return ((seed >> 31) + seed * 2 + 1) ^ 0x873CA9E5;
}

}  // namespace frame_interpolation
