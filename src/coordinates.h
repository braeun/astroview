#ifndef COORDINATES_H
#define COORDINATES_H

#include <cmath>
#include <string>

namespace coordinates {

extern double angleFromString(std::string s);

extern std::string angleToString(double a, int precision=0);


} // namespace coordinates

#endif // COORDINATES_H
