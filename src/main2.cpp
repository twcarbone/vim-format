#include <iostream>

#include "units.h"

using namespace units;

int main()
{
    Angle a1 = Degree { 30.0 };
    std::cout << angle::to_str(a1) << std::endl;

    Angle a2 = angle::from_str("degree", 23.0);

    Angle p1 = PercentFullScale { 50.0 };
    std::cout << angle::to_str(p1) << std::endl;
}
