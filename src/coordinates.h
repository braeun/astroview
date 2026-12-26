/********************************************************************************
 *                                                                              *
 * AstroView - coordinates                                                      *
 *                                                                              *
 * modified: 2026-12-21                                                         *
 *                                                                              *
 ********************************************************************************
 * Copyright (C) Harald Braeuning                                               *
 ********************************************************************************
 * This file is part of AstroView.                                              *
 * AstroView is free software: you can redistribute it and/or modify it         *
 * under the terms of the GNU General Public License as published by the Free   *
 * Software Foundation, either version 3 of the License, or (at your option)    *
 * any later version.                                                           *
 * AstroView is distributed in the hope that it will be useful, but             *
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for  *
 * more details.                                                                *
 * You should have received a copy of the GNU General Public License along with *
 * AstroView. If not, see <https://www.gnu.org/licenses/>.                      *
 ********************************************************************************/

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

/**
 * @brief Convert a string to an angle.
 *
 * The String may be in the form d[:m[:s]] where the last value may be a
 * floating point number.
 * @param s the string
 * @return the angle in radian
 */
extern double angleFromString(std::string s);

/**
 * @brief Convert a string to an hour angle.
 *
 * The String may be in the form h[:m[:s]] where the last value may be a
 * floating point number.
 * @param s the string
 * @return the angle in radian
 */
extern double hourAngleFromString(std::string s);

extern std::string angleToString(double a, int precision=0);

extern std::string hourAngleToString(double a, int precision=0);

extern double distance(const PixelCoordinate& c0, const PixelCoordinate& c);

extern double distance(const WorldCoordinate& c0, const WorldCoordinate& c);

extern double distance(double l0, double b0, double l, double b);

} // namespace coordinates

#endif // COORDINATES_H
