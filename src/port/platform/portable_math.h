#pragma once

// Sine, cosine, tangent, arc tangent, arc cosine, e to the x and 2 to the x with the same results in every build,
// since C libraries round them differently. The float versions give the nearest float, the double versions are
// within 4 last-place steps of the exact value.

#include <cmath>
#include <cstdint>
#include <cstring>

namespace portable_math {

constexpr double kPi = 3.14159265358979323846;
// In radians, the game's angle of 4096 to a turn and the step of its sine tables of 64 to a turn
constexpr double kGameAngleStep = 2 * kPi / 4096;
constexpr double kTableAngleStep = 2 * kPi / 64;

// x less the nearest multiple of a quarter turn, and which quarter that was
inline double reduce(double x, int& quarter)
{
    // A quarter turn in 3 parts, the first 2 short enough that up to 2^20 times them stays exact
    constexpr double kQuarter1 = 0x1.921fb544p+0;
    constexpr double kQuarter2 = 0x1.0b4611a6p-34;
    constexpr double kQuarter3 = 0x1.3198a2e037073p-69;
    const double k = std::floor(x * 0.6366197723675814 + 0.5);
    quarter = int(int64_t(k) & 3);
    return ((x - k * kQuarter1) - k * kQuarter2) - k * kQuarter3;
}

// Their series from -pi/4 to pi/4
inline double sine_near(double r)
{
    const double r2 = r * r;
    double sum = 1.0 / 355687428096000.0;
    sum = -1.0 / 1307674368000.0 + r2 * sum;
    sum = 1.0 / 6227020800.0 + r2 * sum;
    sum = -1.0 / 39916800.0 + r2 * sum;
    sum = 1.0 / 362880.0 + r2 * sum;
    sum = -1.0 / 5040.0 + r2 * sum;
    sum = 1.0 / 120.0 + r2 * sum;
    sum = -1.0 / 6.0 + r2 * sum;
    return r + r * r2 * sum;
}

inline double cosine_near(double r)
{
    const double r2 = r * r;
    double sum = -1.0 / 6402373705728000.0;
    sum = 1.0 / 20922789888000.0 + r2 * sum;
    sum = -1.0 / 87178291200.0 + r2 * sum;
    sum = 1.0 / 479001600.0 + r2 * sum;
    sum = -1.0 / 3628800.0 + r2 * sum;
    sum = 1.0 / 40320.0 + r2 * sum;
    sum = -1.0 / 720.0 + r2 * sum;
    sum = 1.0 / 24.0 + r2 * sum;
    sum = -0.5 + r2 * sum;
    return 1.0 + r2 * sum;
}

inline double sin(double x)
{
    if (x == 0) {
        return x;  // keeps the sign of a zero
    }
    int quarter = 0;
    const double r = reduce(x, quarter);
    switch (quarter) {
    case 0:
        return sine_near(r);
    case 1:
        return cosine_near(r);
    case 2:
        return -sine_near(r);
    default:
        return -cosine_near(r);
    }
}

inline double cos(double x)
{
    int quarter = 0;
    const double r = reduce(x, quarter);
    switch (quarter) {
    case 0:
        return cosine_near(r);
    case 1:
        return -sine_near(r);
    case 2:
        return -cosine_near(r);
    default:
        return sine_near(r);
    }
}

inline double tan(double x)
{
    return sin(x) / cos(x);
}

// Its series for |u| up to 1/8
inline double arc_tangent_near(double u)
{
    const double u2 = u * u;
    double sum = -1.0 / 19.0;
    sum = 1.0 / 17.0 + u2 * sum;
    sum = -1.0 / 15.0 + u2 * sum;
    sum = 1.0 / 13.0 + u2 * sum;
    sum = -1.0 / 11.0 + u2 * sum;
    sum = 1.0 / 9.0 + u2 * sum;
    sum = -1.0 / 7.0 + u2 * sum;
    sum = 1.0 / 5.0 + u2 * sum;
    sum = -1.0 / 3.0 + u2 * sum;
    return u + u * u2 * sum;
}

inline double atan(double x)
{
    if (x != x || x == 0) {
        return x;
    }
    const bool negative = x < 0;
    double a = negative ? -x : x;
    const bool inverted = a > 1;
    if (inverted) {
        a = 1 / a;
    }
    // From the nearest of 0, 1/4, 1/2, 3/4 and 1, whose arc tangents are known
    constexpr double kKnown[5] = {0, 0.24497866312686414, 0.4636476090008061, 0.6435011087932844, 0.7853981633974483};
    const int nearest = int(a * 4 + 0.5);
    const double c = nearest * 0.25;
    double result = kKnown[nearest] + arc_tangent_near((a - c) / (1 + a * c));
    if (inverted) {
        result = kPi / 2 - result;
    }
    return negative ? -result : result;
}

// For x from -1 to 1
inline double acos(double x)
{
    return 2 * atan(std::sqrt((1 - x) / (1 + x)));
}

// 2 to the k, for k from -1022 to 1023
inline double power_of_two(int k)
{
    const uint64_t bits = uint64_t(k + 1023) << 52;
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// e to the r for |r| up to ln 2 / 2
inline double exp_near(double r)
{
    double sum = 1.0 / 6227020800.0;
    sum = 1.0 / 479001600.0 + r * sum;
    sum = 1.0 / 39916800.0 + r * sum;
    sum = 1.0 / 3628800.0 + r * sum;
    sum = 1.0 / 362880.0 + r * sum;
    sum = 1.0 / 40320.0 + r * sum;
    sum = 1.0 / 5040.0 + r * sum;
    sum = 1.0 / 720.0 + r * sum;
    sum = 1.0 / 120.0 + r * sum;
    sum = 1.0 / 24.0 + r * sum;
    sum = 1.0 / 6.0 + r * sum;
    sum = 0.5 + r * sum;
    return 1.0 + r + r * r * sum;
}

// For x from -708 to 709
inline double exp(double x)
{
    // ln 2 in two parts, the first short enough that up to 2^11 times it stays exact
    constexpr double kLn2High = 0x1.62e42feep-1;
    constexpr double kLn2Low = 0x1.a39ef35793c76p-33;
    const double k = std::floor(x * 1.4426950408889634 + 0.5);
    return exp_near((x - k * kLn2High) - k * kLn2Low) * power_of_two(int(k));
}

// For x from -1022 to 1023
inline double exp2(double x)
{
    const double k = std::floor(x + 0.5);
    return exp_near((x - k) * 0.6931471805599453) * power_of_two(int(k));
}

// A value as the sum of two doubles, about 32 digits, for the few inputs where a double result can't tell which float
// is nearest
struct Precise {
    double hi;
    double lo;
};

// a + b and what rounding the sum left out
inline Precise exact_sum(double a, double b)
{
    const double sum = a + b;
    const double b_part = sum - a;
    return {sum, (a - (sum - b_part)) + (b - b_part)};
}

// The same for |a| >= |b|
inline Precise exact_sum_ordered(double a, double b)
{
    const double sum = a + b;
    return {sum, b - (sum - a)};
}

// a * b and what rounding left out of it, each split into halves that multiply exactly
inline Precise exact_multiply(double a, double b)
{
    constexpr double kSplit = 134217729.0;  // 2^27 + 1
    const double rounded = a * b;
    const double ta = kSplit * a, tb = kSplit * b;
    const double a_high = ta - (ta - a), a_low = a - a_high;
    const double b_high = tb - (tb - b), b_low = b - b_high;
    return {rounded, ((a_high * b_high - rounded) + a_high * b_low + a_low * b_high) + a_low * b_low};
}

inline Precise negate(Precise a)
{
    return {-a.hi, -a.lo};
}

inline Precise add(Precise a, Precise b)
{
    const Precise high = exact_sum(a.hi, b.hi);
    const Precise low = exact_sum(a.lo, b.lo);
    const Precise sum = exact_sum_ordered(high.hi, high.lo + low.hi);
    return exact_sum_ordered(sum.hi, sum.lo + low.lo);
}

inline Precise multiply(Precise a, Precise b)
{
    const Precise highs = exact_multiply(a.hi, b.hi);
    return exact_sum_ordered(highs.hi, highs.lo + (a.hi * b.lo + a.lo * b.hi));
}

inline Precise divide(Precise a, Precise b)
{
    const double first = a.hi / b.hi;
    Precise rest = add(a, negate(multiply(b, {first, 0})));
    const double second = rest.hi / b.hi;
    rest = add(rest, negate(multiply(b, {second, 0})));
    const double third = rest.hi / b.hi;
    return add(exact_sum_ordered(first, second), {third, 0});
}

inline Precise square_root(Precise a)
{
    if (a.hi <= 0) {
        return {0, 0};
    }
    const double root = std::sqrt(a.hi);
    const Precise rest = add(a, negate(exact_multiply(root, root)));
    return exact_sum_ordered(root, rest.hi / (2 * root));
}

// The series from -pi/4 to pi/4 to about 32 digits, 1/3!, 1/5!, ... 1/27! with the sign of each term
inline Precise sine_near(Precise r)
{
    static constexpr Precise kTerms[13] = {
        {-0x1.5555555555555p-3, -0x1.5555555555555p-57}, {0x1.1111111111111p-7, 0x1.1111111111111p-63},
        {-0x1.a01a01a01a01ap-13, -0x1.a01a01a01a01ap-73}, {0x1.71de3a556c734p-19, -0x1.c154f8ddc6c00p-73},
        {-0x1.ae64567f544e4p-26, 0x1.c062e06d1f209p-80},  {0x1.6124613a86d09p-33, 0x1.f28e0cc748ebep-87},
        {-0x1.ae7f3e733b81fp-41, -0x1.1d8656b0ee8cbp-97}, {0x1.952c77030ad4ap-49, 0x1.ac981465ddc6cp-103},
        {-0x1.2f49b46814157p-57, -0x1.2650f61dbdcb4p-112}, {0x1.71b8ef6dcf572p-66, 0},
        {-0x1.761b41316381ap-75, 0},                      {0x1.3f3ccdd165fa9p-84, 0},
        {-0x1.d1ab1c2dccea3p-94, 0}};
    const Precise r2 = multiply(r, r);
    Precise sum = kTerms[12];
    for (int i = 11; i >= 0; --i) {
        sum = add(kTerms[i], multiply(r2, sum));
    }
    return add(r, multiply(multiply(r, r2), sum));
}

// 1/2!, 1/4!, ... 1/28! with the sign of each term
inline Precise cosine_near(Precise r)
{
    static constexpr Precise kTerms[14] = {
        {-0.5, 0},                                        {0x1.5555555555555p-5, 0x1.5555555555555p-59},
        {-0x1.6c16c16c16c17p-10, 0x1.f49f49f49f49fp-65},  {0x1.a01a01a01a01ap-16, 0x1.a01a01a01a01ap-76},
        {-0x1.27e4fb7789f5cp-22, -0x1.cbbc05b4fa99ap-76}, {0x1.1eed8eff8d898p-29, -0x1.2aec959e14c06p-83},
        {-0x1.93974a8c07c9dp-37, -0x1.05d6f8a2efd1fp-92}, {0x1.ae7f3e733b81fp-45, 0x1.1d8656b0ee8cbp-101},
        {-0x1.6827863b97d97p-53, -0x1.eec01221a8b0bp-107}, {0x1.e542ba4020225p-62, 0},
        {-0x1.0ce396db7f853p-70, 0},                      {0x1.f2cf01972f578p-80, 0},
        {-0x1.88e85fc6a4e5ap-89, 0},                      {0x1.0a18a2635085dp-98, 0}};
    const Precise r2 = multiply(r, r);
    Precise sum = kTerms[13];
    for (int i = 12; i >= 0; --i) {
        sum = add(kTerms[i], multiply(r2, sum));
    }
    return add({1, 0}, multiply(r2, sum));
}

inline Precise reduce_precise(double x, int& quarter)
{
    constexpr double kQuarter1 = 0x1.921fb544p+0;
    constexpr double kQuarter2 = 0x1.0b4611a6p-34;
    constexpr double kQuarter3 = 0x1.3198a2e037073p-69;
    const double k = std::floor(x * 0.6366197723675814 + 0.5);
    quarter = int(int64_t(k) & 3);
    const Precise r = add(exact_sum(x, -k * kQuarter1), {-k * kQuarter2, 0});
    return add(r, negate(exact_multiply(k, kQuarter3)));
}

inline Precise sin_precise(double x)
{
    int quarter = 0;
    const Precise r = reduce_precise(x, quarter);
    switch (quarter) {
    case 0:
        return sine_near(r);
    case 1:
        return cosine_near(r);
    case 2:
        return negate(sine_near(r));
    default:
        return negate(cosine_near(r));
    }
}

inline Precise cos_precise(double x)
{
    int quarter = 0;
    const Precise r = reduce_precise(x, quarter);
    switch (quarter) {
    case 0:
        return cosine_near(r);
    case 1:
        return negate(sine_near(r));
    case 2:
        return negate(cosine_near(r));
    default:
        return sine_near(r);
    }
}

// -1/3, 1/5, ... 1/33, for |u| up to 1/8
inline Precise arc_tangent_near(Precise u)
{
    static constexpr Precise kTerms[16] = {
        {-0x1.5555555555555p-2, -0x1.5555555555555p-56}, {0x1.999999999999ap-3, -0x1.999999999999ap-57},
        {-0x1.2492492492492p-3, -0x1.2492492492492p-57}, {0x1.c71c71c71c71cp-4, 0x1.c71c71c71c71cp-58},
        {-0x1.745d1745d1746p-4, 0x1.745d1745d1746p-59},  {0x1.3b13b13b13b14p-4, -0x1.3b13b13b13b14p-58},
        {-0x1.1111111111111p-4, -0x1.1111111111111p-60}, {0x1.e1e1e1e1e1e1ep-5, 0x1.e1e1e1e1e1e1ep-61},
        {-0x1.af286bca1af28p-5, -0x1.af286bca1af28p-59}, {0x1.8618618618618p-5, 0},
        {-0x1.642c8590b2164p-5, 0},                      {0x1.47ae147ae147bp-5, 0},
        {-0x1.2f684bda12f68p-5, 0},                      {0x1.1a7b9611a7b96p-5, 0},
        {-0x1.0842108421084p-5, 0},                      {0x1.f07c1f07c1f08p-6, 0}};
    const Precise u2 = multiply(u, u);
    Precise sum = kTerms[15];
    for (int i = 14; i >= 0; --i) {
        sum = add(kTerms[i], multiply(u2, sum));
    }
    return add(u, multiply(multiply(u, u2), sum));
}

inline Precise atan_precise(Precise x)
{
    const bool negative = x.hi < 0;
    Precise a = negative ? negate(x) : x;
    const bool inverted = a.hi > 1;
    if (inverted) {
        a = divide({1, 0}, a);
    }
    // 0, the arc tangents of 1/4, 1/2 and 3/4, and pi/4
    static constexpr Precise kKnown[5] = {{0, 0},
                                          {0x1.f5b75f92c80ddp-3, 0x1.8ab6e3cf7afbdp-57},
                                          {0x1.dac670561bb4fp-2, 0x1.a2b7f222f65e2p-56},
                                          {0x1.4978fa3269ee1p-1, 0x1.2419a87f2a458p-56},
                                          {0x1.921fb54442d18p-1, 0x1.1a62633145c07p-55}};
    const int nearest = int(a.hi * 4 + 0.5);
    const double c = nearest * 0.25;
    const Precise u = divide(add(a, {-c, 0}), add({1, 0}, multiply(a, {c, 0})));
    Precise result = add(kKnown[nearest], arc_tangent_near(u));
    if (inverted) {
        result = add({0x1.921fb54442d18p+0, 0x1.1a62633145c07p-54}, negate(result));
    }
    return negative ? negate(result) : result;
}

inline Precise acos_precise(double x)
{
    if (x == -1) {
        return {0x1.921fb54442d18p+1, 0x1.1a62633145c07p-53};
    }
    const Precise half = atan_precise(square_root(divide(exact_sum(1, -x), exact_sum(1, x))));
    return {2 * half.hi, 2 * half.lo};
}

// The float one step from f toward plus or minus infinity
inline float float_step(float f, bool up)
{
    uint32_t bits;
    std::memcpy(&bits, &f, sizeof(bits));
    if ((bits & 0x7FFFFFFFu) == 0) {
        bits = up ? 1u : 0x80000001u;
    } else if ((bits >> 31) == 0) {
        bits = up ? bits + 1 : bits - 1;
    } else {
        bits = up ? bits - 1 : bits + 1;
    }
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

// One last-place step of a double
inline double double_step(double d)
{
    uint64_t bits;
    std::memcpy(&bits, &d, sizeof(bits));
    const uint64_t exponent = (bits >> 52) & 0x7FF;
    if (exponent <= 52) {
        return 0x1p-1074;
    }
    bits = (exponent - 52) << 52;
    double step;
    std::memcpy(&step, &bits, sizeof(step));
    return step;
}

// Within 16 last-place steps of a point halfway between two floats, the precise result decides
template <typename PreciseResult>
inline float nearest_float(double value, PreciseResult precise)
{
    const float rounded = float(value);
    if (value != value) {
        return rounded;
    }
    const double below = float_step(rounded, false), above = float_step(rounded, true);
    const double low_middle = (below + double(rounded)) / 2, high_middle = (double(rounded) + above) / 2;
    const double room = 16 * double_step(value);
    if (std::fabs(value - low_middle) > room && std::fabs(value - high_middle) > room) {
        return rounded;
    }
    const Precise exact = precise();
    if ((exact.hi - high_middle) + exact.lo > 0) {
        return float(above);
    }
    if ((exact.hi - low_middle) + exact.lo < 0) {
        return float(below);
    }
    return rounded;
}

inline float sin(float x)
{
    return nearest_float(sin(double(x)), [x] { return sin_precise(double(x)); });
}

inline float cos(float x)
{
    return nearest_float(cos(double(x)), [x] { return cos_precise(double(x)); });
}

inline float tan(float x)
{
    return nearest_float(tan(double(x)), [x] { return divide(sin_precise(double(x)), cos_precise(double(x))); });
}

inline float atan(float x)
{
    if (x != x || x == 0) {
        return x;
    }
    return nearest_float(atan(double(x)), [x] { return atan_precise({double(x), 0}); });
}

inline float acos(float x)
{
    return nearest_float(acos(double(x)), [x] { return acos_precise(double(x)); });
}

}  // namespace portable_math
