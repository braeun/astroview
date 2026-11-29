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
    s = s.substr(p+1);
    sec = std::stod(s);
  }
  double a = sign * (deg + min / 60.0 + sec / 3600.0);
  return a * M_PI / 180.0;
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

double distance(double l0, double b0, double l, double b)
{
  double v = std::sin(b0) * std::sin(b) + std::cos(b0) * std::cos(b) * cos(l-l0);
  return std::acos(v);
}

} // namespace coordinates
