#ifndef UNITS_H
#define UNITS_H

#include <string>
#include <variant>

#define UNITS_TYPE_LIST(X) \
    X(Degree)              \
    X(Radian)              \
    X(PercentFullScale)

/**
 *  SYNOPSIS
 *
 *      Type-safe units.
 */
namespace units
{
#define X(name)       \
    struct name       \
    {                 \
        double value; \
    };
UNITS_TYPE_LIST(X)
#undef X

using Angle = std::variant<Degree, Radian, PercentFullScale>;
using AbsoluteAngle = std::variant<Degree, Radian>;

namespace angle
{
    std::string to_str(const Angle& a);
    Angle from_str(const std::string& s, double v);

    Degree to_deg(const AbsoluteAngle& a);
    Degree to_deg(const PercentFullScale& p, const AbsoluteAngle& full_scale);
    Radian to_rad(const AbsoluteAngle& a);
    Radian to_rad(const PercentFullScale& p, const AbsoluteAngle& full_scale);
    PercentFullScale to_percent_full_scale(const AbsoluteAngle& a, const AbsoluteAngle& full_scale);
}

}
#endif  // UNITS_H
