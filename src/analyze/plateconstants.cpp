#include "plateconstants.h"
#include "../io/json.hpp"
#include <spdlog/spdlog.h>
#include <Eigen/Dense>
#include <QTextStream>
#include <cstring>
#include <sstream>

#undef eigen_assert
#define eigen_assert(x) \
if (!(x)) { throw (std::runtime_error("Put your message here")); }

extern const char* analyseLogger;

const char* PlateConstants::ID = "plateconstants";

PlateConstants::PlateConstants():
  focalLength(0),
  focalLength_stddev(0),
  focalLength_unit("px"),
  ra0(0),
  de0(0)
{
  memset(constants,0,sizeof(constants));
}

std::string PlateConstants::getId() const
{
  return ID;
}


double PlateConstants::getFocalLength() const
{
  return focalLength;
}

double PlateConstants::getFocalLengthStddev() const
{
  return focalLength_stddev;
}

WorldCoordinate PlateConstants::fromXY(double x, double y) const
{
  WorldCoordinate s;
  s.x = constants[0] * x + constants[1] * y + constants[2];
  s.y = constants[3] * x + constants[4] * y + constants[5];
  return fromStandard(s);
}

PixelCoordinate PlateConstants::toXY(double l, double b) const
{
  WorldCoordinate s = toStandard({.x=l,.y=b});
  double tmp1 = constants[3] * (s.x - constants[2]) / constants[0] + constants[5];
  double tmp2 = constants[4] - constants[3] * constants[1] / constants[0];
  double y = (s.y - tmp1) / tmp2;
  double x = (s.x - constants[1] * y - constants[2]) / constants[0];
  return{.x=static_cast<int>(x),.y=static_cast<int>(y)};
}

bool PlateConstants::isVisible(double l, double b) const
{
  return (sin(de0) * sin(b) + cos(de0) * cos(b) * cos(l-ra0)) >= 0;
}

bool PlateConstants::fit(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb, int w, int  h, double pixelsize)
{
  imgWidth = w;
  imgHeight = h;
  size_t npoints = std::min(screenxy.size(),lb.size());
  if (npoints < 3)
  {
    spdlog::get(analyseLogger)->warn("At least 3 points are required for fitting.");
    return false;
  }
  calculateFocalLength(screenxy,lb,pixelsize);
  ra0 = 0.0;
  de0 = 0.0;
  for (const auto& c : lb)
  {
    ra0 += c.x;
    de0 += c.y;
  }
  ra0 /= lb.size();
  de0 /= lb.size();
  if (fitPlateConstants(screenxy,lb))
  {
    // improve on ra0, de0
    auto c = fromXY(imgWidth/2.0,imgHeight/2.0);
    ra0 = c.x;
    de0 = c.y;
    spdlog::get(analyseLogger)->info("New center: RA: {}  De: {}",coordinates::hourAngleToString(ra0),coordinates::angleToString(de0));
    fitPlateConstants(screenxy,lb);
  }
  return true;
}

QString PlateConstants::getInfo() const
{
  QString txt;
  QTextStream s(&txt,QTextStream::WriteOnly);
  s << "Plate Data:" << Qt::endl;
  s << "  RA0: " << coordinates::hourAngleToString(ra0).c_str() << Qt::endl;
  s << "  De0: " << coordinates::angleToString(de0).c_str() << Qt::endl;
  s << "  Constants:" << Qt::endl;
  for (size_t i=0;i<6;++i)
  {
    s << "    " << static_cast<char>('A'+i) << ": " << constants[i] << Qt::endl;
  }
  s << "    RMS: " << rms << Qt::endl;
  s << "Optics Data:" << Qt::endl;
  s << "   f: " << focalLength << " +- " << focalLength_stddev << " " << QString::fromStdString(focalLength_unit) << Qt::endl;
  return txt;
}

nlohmann::json PlateConstants::toJson() const
{
  nlohmann::json json;
  json["focallength"] = focalLength;
  json["focallength_stddev"] = focalLength_stddev;
  json["focallength_unit"] = focalLength_unit;
  json["ra0"] = ra0;
  json["de0"] = de0;
  json["imgwidth"] = imgWidth;
  json["imgheight"] = imgHeight;
  json["rms"] = rms;
  nlohmann::json jm;
  for (size_t i=0;i<6;++i)
  {
    jm.push_back(constants[i]);
  }
  json["constants"] = jm;
  return json;
}

std::unique_ptr<PlateConstants> PlateConstants::fromJson(const nlohmann::json& json)
{
  std::unique_ptr<PlateConstants> pc(new PlateConstants());
  pc->focalLength = json.value("focallength",0.0);
  pc->focalLength_stddev = json.value("focallength_stddev",0.0);
  pc->focalLength_unit = json.value("focallength_unit","");
  pc->ra0 = json.value("ra0",0.0);
  pc->de0 = json.value("de0",0.0);
  pc->imgWidth = json.value("imgwidth",0);
  pc->imgHeight = json.value("imgheight",0);
  pc->rms = json.value("rms",0.0);
  auto tmp = json["constants"];
  for (size_t i=0;i<6;++i)
  {
    pc->constants[i] = tmp[i].get<double>();
  }
  return pc;
}





void PlateConstants::calculateFocalLength(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb, double pixelsize)
{
  double sum = 0;
  double sum2 = 0;
  int n = 0;
  size_t npoints = std::min(screenxy.size(),lb.size());
  for (size_t i=0;i<npoints-1;++i)
  {
    for (size_t j=i+1;j<npoints;++j)
    {
      double da = coordinates::distance(lb[i],lb[j]);
      double ds = coordinates::distance(screenxy[i],screenxy[j]);
      if (da != 0 && ds != 0)
      {
        double f = ds / da;
        sum += f;
        sum2 += f * f;
        ++n;
      }
    }
  }
  if (n > 0)
  {
    focalLength = sum / n;
    focalLength_stddev = 0;
    if (n > 1)
    {
      focalLength_stddev = std::sqrt((n*sum2-sum*sum)/(n*(n-1)));
    }
    focalLength_unit = "px";
    if (!std::isnan(pixelsize))
    {
      focalLength *= pixelsize;
      focalLength_stddev *= pixelsize;
      focalLength_unit = "m";
    }
    std::ostringstream os;
    os << "focal length = " << focalLength << " +- " << focalLength_stddev << " " << focalLength_unit;
    spdlog::get(analyseLogger)->info(os.str());
  }
}

// /*
// https://phys.libretexts.org/Bookshelves/Astronomy__Cosmology/Celestial_Mechanics_(Tatum)/11%3A_Photographic_Astrometry/11.02%3A_Standard_Coordinates_and_Plate_Constants
// */
// WorldCoordinate PlateConstants::toStandard(const WorldCoordinate& c) const
// {
//   WorldCoordinate s;
//   s.x = sin(c.x-ra0) / (sin(de0)*tan(c.y)+cos(de0)*cos(c.x-ra0));
//   s.y = (tan(c.y)-tan(de0)*cos(c.x-ra0))/(tan(de0)*tan(c.y)+cos(c.x-ra0));
//   return s;
// }

// WorldCoordinate PlateConstants::fromStandard(const WorldCoordinate& s) const
// {
//   WorldCoordinate c;
//   // c.x = atan2(s.x,cos(de0)-s.y*sin(de0)) + ra0;
//   // c.y = atan2((s.y*cos(de0)+sin(de0))*sin(c.x-ra0),s.x);
//   c.x = atan(s.x/cos(de0)-s.y*sin(de0)) + ra0;
//   c.y = atan((s.y*cos(de0)+sin(de0))*sin(c.x-ra0)/s.x);
//   if (fabs(c.y) >= M_PI/2.0)
//   {
//     spdlog::get(analyseLogger)->warn("Illegal declination");
//   }
//   return c;
// }

/*
https://nexsci.caltech.edu/workshop/2005/presentations/Girard_coordinates.pdf
*/
WorldCoordinate PlateConstants::toStandard(const WorldCoordinate& c) const
{
  WorldCoordinate s;
  s.x = cos(c.y)*sin(c.x-ra0) / (sin(de0)*sin(c.y)+cos(c.y)*cos(de0)*cos(c.x-ra0));
  s.y = (sin(c.y)*cos(de0)-cos(c.y)*sin(de0)*cos(c.x-ra0))/(sin(de0)*sin(c.y)+cos(c.y)*cos(de0)*cos(c.x-ra0));
  return s;
}

WorldCoordinate PlateConstants::fromStandard(const WorldCoordinate& s) const
{
  WorldCoordinate c;
  c.x = atan2(s.x,cos(de0)-s.y*sin(de0)) + ra0;
  c.y = asin((sin(de0)+s.y*cos(de0))/(sqrt(1+s.x*s.x+s.y*s.y)));
  return c;
}



bool PlateConstants::fitPlateConstants(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb)
{
  size_t npoints = std::min(screenxy.size(),lb.size());
  Eigen::MatrixXd M(2*npoints,6);
  Eigen::VectorXd b(2*npoints);
  int r = 0;
  for (size_t i=0;i<npoints;++i)
  {
    WorldCoordinate s = toStandard(lb[i]);
    M(r,0) = screenxy[i].x;
    M(r,1) = screenxy[i].y;
    M(r,2) = 1;
    M(r,3) = 0;
    M(r,4) = 0;
    M(r,5) = 0;
    b(r) = s.x;
    ++r;
    M(r,0) = 0;
    M(r,1) = 0;
    M(r,2) = 0;
    M(r,3) = screenxy[i].x;
    M(r,4) = screenxy[i].y;
    M(r,5) = 1;
    b(r) = s.y;
    ++r;
  }
  auto solver = M.colPivHouseholderQr();
  auto x = solver.solve(b);
  if (solver.info() == Eigen::Success)
  {
    std::ostringstream os;
    // os << M << std::endl;
    // os << b << std::endl;
    os << "The solution is:\n" << x << std::endl;
    spdlog::get(analyseLogger)->info(os.str());

    for (size_t i=0;i<6;++i)
    {
      constants[i] = x(i);
    }
    double sum = 0;
    for (size_t i=0;i<npoints;++i)
    {
      auto xy = toXY(lb[i].x,lb[i].y);
      double dx = screenxy[i].x - xy.x;
      double dy = screenxy[i].y - xy.y;
      sum += dx * dx + dy * dy;
    }
    rms = std::sqrt(sum/npoints);
    {
      std::ostringstream os;
      os << "rms = " << rms << " px";
      spdlog::get(analyseLogger)->info(os.str());
    }
  }
  else
  {
    memset(constants,0,sizeof(constants));
    constants[0] = 1;
    constants[3] = 1;
  }
  return solver.info() == Eigen::Success;
}


