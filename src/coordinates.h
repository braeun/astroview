#ifndef COORDINATES_H
#define COORDINATES_H

#include <cmath>
#include <string>

/**
 * @brief Structure containing a world coordinate.
 *
 * The nature of the coordinate is not defined by this class. Values may
 * be angles, etc.
 */
struct WorldCoordinate
{
  double x = 0;
  double y = 0;
};

struct PixelCoordinate
{
  int x = -1;
  int y = -1;
};

namespace coordinates {

extern double angleFromString(std::string s);

extern std::string angleToString(double a, int precision=0);

extern double distance(double l0, double b0, double l, double b);

} // namespace coordinates

#endif // COORDINATES_H
