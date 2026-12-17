#pragma once
// Vectors, 3 x 3 matrices (by rows, as the game keeps them) and turns as quaternions
#include "platform/portable_math.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace scene_math {

struct Vec3 {
    float x, y, z;
};

inline Vec3 operator+(Vec3 a, Vec3 b)
{
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vec3 operator-(Vec3 a, Vec3 b)
{
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vec3 operator*(Vec3 a, float s)
{
    return {a.x * s, a.y * s, a.z * s};
}

inline float dot(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vec3 cross(Vec3 a, Vec3 b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

inline float length(Vec3 a)
{
    return std::sqrt(dot(a, a));
}

inline Vec3 lerp(Vec3 a, Vec3 b, float t)
{
    return a + (b - a) * t;
}

inline Vec3 vec(const float* v)
{
    return {v[0], v[1], v[2]};
}

inline void store(Vec3 v, float* out)
{
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

inline Vec3 apply(const float* m, Vec3 v)
{
    return {m[0] * v.x + m[1] * v.y + m[2] * v.z, m[3] * v.x + m[4] * v.y + m[5] * v.z,
            m[6] * v.x + m[7] * v.y + m[8] * v.z};
}

inline void multiply(const float* a, const float* b, float* out)
{
    float result[9];
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            result[r * 3 + c] = a[r * 3] * b[c] + a[r * 3 + 1] * b[3 + c] + a[r * 3 + 2] * b[6 + c];
        }
    }
    std::memcpy(out, result, sizeof(result));
}

inline Vec3 column(const float* m, int c)
{
    return {m[c], m[3 + c], m[6 + c]};
}

inline void set_column(float* m, int c, Vec3 v)
{
    m[c] = v.x;
    m[3 + c] = v.y;
    m[6 + c] = v.z;
}

inline bool invert(const float* m, float* out)
{
    const float c00 = m[4] * m[8] - m[5] * m[7], c01 = m[5] * m[6] - m[3] * m[8], c02 = m[3] * m[7] - m[4] * m[6];
    const float determinant = m[0] * c00 + m[1] * c01 + m[2] * c02;
    if (std::fabs(determinant) < 1e-9f) {
        return false;
    }
    const float s = 1 / determinant;
    out[0] = c00 * s;
    out[1] = (m[2] * m[7] - m[1] * m[8]) * s;
    out[2] = (m[1] * m[5] - m[2] * m[4]) * s;
    out[3] = c01 * s;
    out[4] = (m[0] * m[8] - m[2] * m[6]) * s;
    out[5] = (m[2] * m[3] - m[0] * m[5]) * s;
    out[6] = c02 * s;
    out[7] = (m[1] * m[6] - m[0] * m[7]) * s;
    out[8] = (m[0] * m[4] - m[1] * m[3]) * s;
    return true;
}

struct Quaternion {
    float w, x, y, z;
};

inline Quaternion from_rotation(const float* m)
{
    Quaternion q;
    const float trace = m[0] + m[4] + m[8];
    if (trace > 0) {
        const float s = 2 * std::sqrt(trace + 1);
        q = {s / 4, (m[7] - m[5]) / s, (m[2] - m[6]) / s, (m[3] - m[1]) / s};
    } else if (m[0] > m[4] && m[0] > m[8]) {
        const float s = 2 * std::sqrt(1 + m[0] - m[4] - m[8]);
        q = {(m[7] - m[5]) / s, s / 4, (m[1] + m[3]) / s, (m[2] + m[6]) / s};
    } else if (m[4] > m[8]) {
        const float s = 2 * std::sqrt(1 + m[4] - m[0] - m[8]);
        q = {(m[2] - m[6]) / s, (m[1] + m[3]) / s, s / 4, (m[5] + m[7]) / s};
    } else {
        const float s = 2 * std::sqrt(1 + m[8] - m[0] - m[4]);
        q = {(m[3] - m[1]) / s, (m[2] + m[6]) / s, (m[5] + m[7]) / s, s / 4};
    }
    const float size = std::sqrt(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    return {q.w / size, q.x / size, q.y / size, q.z / size};
}

inline void to_rotation(const Quaternion& q, float* m)
{
    const float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z, xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z,
                wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
    m[0] = 1 - 2 * (yy + zz);
    m[1] = 2 * (xy - wz);
    m[2] = 2 * (xz + wy);
    m[3] = 2 * (xy + wz);
    m[4] = 1 - 2 * (xx + zz);
    m[5] = 2 * (yz - wx);
    m[6] = 2 * (xz - wy);
    m[7] = 2 * (yz + wx);
    m[8] = 1 - 2 * (xx + yy);
}

inline float quaternion_dot(const Quaternion& a, const Quaternion& b)
{
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}

// The turn b, then the turn a
inline Quaternion operator*(const Quaternion& a, const Quaternion& b)
{
    return {a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z, a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
            a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x, a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w};
}

inline Quaternion turned_back(const Quaternion& q)
{
    return {q.w, -q.x, -q.y, -q.z};
}

// By `angle` radians about an axis 1 long
inline Quaternion turn_about(Vec3 axis, double angle)
{
    const float sine = float(portable_math::sin(angle / 2));
    return {float(portable_math::cos(angle / 2)), axis.x * sine, axis.y * sine, axis.z * sine};
}

// In radians, the shorter way around
inline float angle_between(const Quaternion& a, const Quaternion& b)
{
    return 2 * portable_math::acos(std::min(1.0f, std::fabs(quaternion_dot(a, b))));
}

// Along the shorter way around
inline Quaternion slerp(const Quaternion& a, Quaternion b, float t)
{
    float cosine = quaternion_dot(a, b);
    if (cosine < 0) {
        b = {-b.w, -b.x, -b.y, -b.z};
        cosine = -cosine;
    }
    float wa = 1 - t, wb = t;
    if (cosine < 0.9995f) {
        const float angle = portable_math::acos(cosine), sine = portable_math::sin(angle);
        wa = portable_math::sin((1 - t) * angle) / sine;
        wb = portable_math::sin(t * angle) / sine;
    }
    Quaternion q{wa * a.w + wb * b.w, wa * a.x + wb * b.x, wa * a.y + wb * b.y, wa * a.z + wb * b.z};
    const float size = std::sqrt(quaternion_dot(q, q));
    return {q.w / size, q.x / size, q.y / size, q.z / size};
}

// A matrix as a rotation times a scale for each column (the game's ScaleMatrix scales columns). A mirrored matrix
// keeps a proper rotation with a negative scale. False when two columns have no length.
inline bool split_scale(const float* m, Quaternion& rotation, float* scale)
{
    Vec3 columns[3];
    int flat = -1;
    for (int c = 0; c < 3; ++c) {
        columns[c] = column(m, c);
        scale[c] = length(columns[c]);
        if (scale[c] < 1e-6f) {
            if (flat >= 0) {
                return false;
            }
            flat = c;
        } else {
            columns[c] = columns[c] * (1 / scale[c]);
        }
    }
    if (flat >= 0) {
        const Vec3 across = cross(columns[(flat + 1) % 3], columns[(flat + 2) % 3]);
        const float size = length(across);
        if (size < 1e-6f) {
            return false;
        }
        columns[flat] = across * (1 / size);
        scale[flat] = 0;
    }
    if (dot(columns[0], cross(columns[1], columns[2])) < 0) {
        columns[2] = columns[2] * -1;
        scale[2] = -scale[2];
    }
    float pure[9];
    for (int c = 0; c < 3; ++c) {
        set_column(pure, c, columns[c]);
    }
    rotation = from_rotation(pure);
    return true;
}

// The matrix split_scale took apart
inline void join_scale(const Quaternion& rotation, const float* scale, float* m)
{
    to_rotation(rotation, m);
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            m[r * 3 + c] *= scale[c];
        }
    }
}

}  // namespace scene_math
