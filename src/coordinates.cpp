/********************************************************************************
 *                                                                              *
 * AstroView - coordinates                                                      *
 *                                                                              *
 * modified: 2026-12-24                                                         *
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

#include "coordinates.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

namespace coordinates {

double angleFromString(std::string s)
{
  auto p = s.find(':');
  if (p == std::string::npos) /* assume standard number format */
  {
    return std::stod(s)* M_PI / 180.0;
  }
  double deg = std::stod(s.substr(0,p));
  int sign = deg < 0 ? -1 : 1;
  deg = std::fabs(deg);
  double min = 0;
  double sec = 0;
  s = s.substr(p+1);
  p = s.find(':');
  if (p == std::string::npos)
  {
    min = std::stod(s);
  }
  else
  {
    std::string m = s.substr(0,p);
    min = std::stod(m);
    s = s.substr(p+1);
    sec = std::stod(s);
  }
  double a = sign * (deg + min / 60.0 + sec / 3600.0);
  return a * M_PI / 180.0;
}

double hourAngleFromString(std::string s)
{
  return angleFromString(s) * 15.0;
}

std::string angleToString(double a, int precision)
{
  a *= 180.0 / M_PI;
  double aa = std::fabs(a);
  int deg = static_cast<int>(aa);
  aa = (aa - deg) * 60;
  int min = static_cast<int>(aa);
  aa = (aa - min) * 60;
  int sec = static_cast<int>(aa);
  std::ostringstream os;
  if (a < 0) os << '-';
  os << deg;
  os << ':';
  os << std::setfill('0') << std::setw(2);
  os << min;
  os << ':';
  os << std::setfill('0') << std::setw(2);
  os << sec;
  if (precision > 0)
  {
    aa -= sec;
    std::ostringstream fs;
    fs << std::fixed << std::setprecision(precision) << aa;
    os << fs.str().substr(1);
  }
  return os.str();
}

std::string hourAngleToString(double a, int precision)
{
  a /= 15.0;
  return angleToString(a,precision);
}

double distance(const PixelCoordinate& c0, const PixelCoordinate& c)
{
  int dx = c0.x - c.x;
  int dy = c0.y - c.y;
  return std::sqrt(dx*dx+dy*dy);
}

double distance(const WorldCoordinate& c0, const WorldCoordinate& c)
{
  return distance(c0.x,c0.y,c.x,c.y);
}

double distance(double l0, double b0, double l, double b)
{
  double v = std::sin(b0) * std::sin(b) + std::cos(b0) * std::cos(b) * std::cos(l-l0);
  return std::acos(v);
}

} // namespace coordinates
