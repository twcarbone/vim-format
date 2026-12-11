#include <cmath>
#include <stdexcept>

#include "units.h"

using namespace units;

namespace
{
struct AngleToStr
{
    std::string operator()(const Degree& d)
    {
        return std::to_string(d.value) + " deg";
    }

    std::string operator()(const Radian& r)
    {
        return std::to_string(r.value) + " rad";
    }

    std::string operator()(const PercentFullScale& p)
    {
        return std::to_string(p.value) + " %";
    }
};

struct AbsoluteAngleToDegree
{
    Degree operator()(const Degree& d)
    {
        return d;
    }

    Degree operator()(const Radian& r)
    {
        return Degree { r.value * (180.0 / M_PI) };
    }
};

}

std::string angle::to_str(const Angle& angle)
{
    return std::visit(AngleToStr {}, angle);
}

Angle angle::from_str(const std::string& angle, double value)
{
    if (angle == "degree")
    {
        return Degree { value };
    }

    if (angle == "radian")
    {
        return Radian { value };
    }

    if (angle == "percent")
    {
        return PercentFullScale { value };
    }

    throw std::invalid_argument(std::string(__PRETTY_FUNCTION__) + ": invalid angle string '" + angle + "'");
}

Degree angle::to_deg(const PercentFullScale& p, const AbsoluteAngle& full_scale)
{
    Degree fs = angle::to_deg(full_scale);
    return Degree { (p.value / 100.0) * fs.value };
}

PercentFullScale angle::to_percent_full_scale(const AbsoluteAngle& a, const AbsoluteAngle& full_scale)
{
    Degree d = angle::to_deg(a);
    Degree fs = angle::to_deg(full_scale);
    return PercentFullScale { (d.value / fs.value) * 100.0 };
}
