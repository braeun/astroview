#include "bodycoordinates.h"
#include "../io/json.hpp"
#include <spdlog/spdlog.h>
#include <Eigen/Dense>
#include <QTextStream>
#include <cmath>
#include <iostream>
#include <sstream>

#undef eigen_assert
#define eigen_assert(x) \
if (!(x)) { throw (std::runtime_error("Put your message here")); }

extern const char* analyseLogger;

const char* BodyCoordinates::ID = "bodycoordinates";

BodyCoordinates::BodyCoordinates(double radius, double l0, double b0):
  l0(l0),
  b0(b0),
  r(radius),
  xNeg(false),
  yNeg(false),
  scale(1.0),
  angle(0.0),
  rms(0.0),
  m{{1,0,0},{0,1,0}}
{
}

std::string BodyCoordinates::getId() const
{
  return ID;
}


double BodyCoordinates::getL0() const
{
  return l0;
}

void BodyCoordinates::setL0(double v)
{
  l0 = v;
}

double BodyCoordinates::getB0() const
{
  return b0;
}

void BodyCoordinates::setB0(double v)
{
  b0 = v;
}

double BodyCoordinates::getR() const
{
  return r;
}

void BodyCoordinates::setR(double v)
{
  r = v;
}

int BodyCoordinates::getImgWidth() const
{
  return imgWidth;
}

void BodyCoordinates::setImgWidth(int newImgWidth)
{
  imgWidth = newImgWidth;
}

int BodyCoordinates::getImgHeight() const
{
  return imgHeight;
}

void BodyCoordinates::setImgHeight(int newImgHeight)
{
  imgHeight = newImgHeight;
}

bool BodyCoordinates::getXNeg() const
{
  return xNeg;
}

void BodyCoordinates::setXNeg(bool newXNeg)
{
  xNeg = newXNeg;
}

bool BodyCoordinates::getYNeg() const
{
  return yNeg;
}

void BodyCoordinates::setYNeg(bool newYNeg)
{
  yNeg = newYNeg;
}

double BodyCoordinates::getScale() const
{
  return scale;
}

void BodyCoordinates::setScale(double newScale)
{
  scale = newScale;
}

double BodyCoordinates::getAngle() const
{
  return angle;
}

void BodyCoordinates::setAngle(double newAngle)
{
  angle = newAngle;
}

double BodyCoordinates::getRms() const
{
  return rms;
}

void BodyCoordinates::setRms(double newRms)
{
  rms = newRms;
}

const std::vector<std::vector<double>>& BodyCoordinates::getM() const
{
  return m;
}

void BodyCoordinates::setM(const std::vector<std::vector<double>>& v)
{
  if (m.size() == 2 && m[0].size() == 3 && m[1].size() == 3)
  {
    m = v;
  }
  else
  {
    throw std::runtime_error("Invalid matrix size");
  }
}

PixelCoordinate BodyCoordinates::toXY(double l, double b) const
{
  auto xy = toXY0(l,b);
  double x = m[0][0] * xy.x + m[0][1] * xy.y + m[0][2];
  double y = m[1][0] * xy.x + m[1][1] * xy.y + m[1][2];
  if (xNeg) x += imgWidth;
  if (yNeg) y *= -1;
  return {.x=(int)x,.y=(int)y};
}

WorldCoordinate BodyCoordinates::fromXY(double x, double y) const
{
  if (xNeg) x = x - imgWidth;
  if (yNeg) y *= -1;
  x -= m[0][2];
  y -= m[1][2];
  double x1 = (x - m[0][1] * y / m[1][1]) / (m[0][0]- m[0][1] * m[1][0] / m[1][1]);
  double y1 = (y - m[1][0] * x1) / m[1][1];
  double rho = sqrt(x1*x1+y1*y1);
  double c = asin(rho/r);
  double b = asin(cos(c)*sin(b0) + (y1*sin(c)*cos(b0))/rho);
  double l = l0 + atan2(x1*sin(c),rho*cos(c)*cos(b0)-y1*sin(c)*sin(b0));
  return {.x=l,.y=b};
}

bool BodyCoordinates::isVisible(double l, double b) const
{
  return (sin(b0) * sin(b) + cos(b0) * cos(b) * cos(l-l0)) >= 0;
}

bool BodyCoordinates::fitScale(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb, int w, int  h)
{
  imgWidth = w;
  imgHeight = h;
  xNeg = false;
  yNeg = false;
  size_t npoints = std::min(screenxy.size(),lb.size());
  if (npoints < 3)
  {
    spdlog::get(analyseLogger)->warn("At least 3 points are required for fitting.");
    return false;
  }
  std::vector<WorldCoordinate> xy;
  for (const auto& p : lb)
  {
    xy.push_back(toXY0(p.x,p.y));
  }
  for (size_t i=0;i<npoints-1;++i)
  {
    if (screenxy[i+1].x != screenxy[i].x)
    {
      xNeg = (screenxy[i+1].x > screenxy[i].x && xy[i+1].x < xy[i].x);
      break;
    }
  }
  for (size_t i=0;i<npoints-1;++i)
  {
    if (screenxy[i+1].y != screenxy[i].y)
    {
      yNeg = (screenxy[1].y > screenxy[0].y && xy[1].y < xy[0].y);
      break;
    }
  }
  std::vector<WorldCoordinate> sxy;
  for (const auto& p : screenxy)
  {
    double x = p.x;
    if (xNeg) x = x - w;
    double y = p.y;
    if (yNeg) y *= -1;
    sxy.push_back({.x=x,.y=y});
  }
  Eigen::MatrixXd M(2*npoints,6);
  Eigen::VectorXd b(2*npoints);
  int r = 0;
  for (size_t i=0;i<npoints;++i)
  {
    M(r,0) = xy[i].x;
    M(r,1) = xy[i].y;
    M(r,2) = 1;
    M(r,3) = 0;
    M(r,4) = 0;
    M(r,5) = 0;
    b(r) = sxy[i].x;
    ++r;
    M(r,0) = 0;
    M(r,1) = 0;
    M(r,2) = 0;
    M(r,3) = xy[i].x;
    M(r,4) = xy[i].y;
    M(r,5) = 1;
    b(r) = sxy[i].y;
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

    m[0][0] = x(0);
    m[0][1] = x(1);
    m[0][2] = x(2);
    m[1][0] = x(3);
    m[1][1] = x(4);
    m[1][2] = x(5);
    angle = atan2(m[1][0],m[0][0]);
    scale = m[0][0] / cos(angle);
    {
      std::ostringstream os;
      os << "scale = " << scale << " px/m   angle = " << angle*180.0/M_PI << " deg";
      spdlog::get(analyseLogger)->info(os.str());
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
      os << "rms = " << rms << " px/m";
      spdlog::get(analyseLogger)->info(os.str());
    }
  }
  else
  {
    m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
    m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
  }
  return true;
}

QString BodyCoordinates::getInfo() const
{
  QString txt;
  QTextStream s(&txt,QTextStream::WriteOnly);
  s << "Body Data:" << Qt::endl;
  s << "  L0: " << coordinates::angleToString(l0).c_str() << Qt::endl;
  s << "  B0: " << coordinates::angleToString(b0).c_str() << Qt::endl;
  s << "   R: " << r << " m" << Qt::endl;
  s << "Fit:" << Qt::endl;
  s << "  Scale: " << scale << "px/m" << Qt::endl;
  s << "  Angle: " << angle*180.0/M_PI << "°" << Qt::endl;
  s << "    RMS: " << rms << "px/m" << Qt::endl;
return txt;
}

nlohmann::json BodyCoordinates::toJson() const
{
  nlohmann::json json;
  json["l0"] = l0;
  json["b0"] = b0;
  json["r"] = r;
  json["imgwidth"] = imgWidth;
  json["imgheight"] = imgHeight;
  json["xneg"] = xNeg;
  json["yneg"] = yNeg;
  json["scale"] = scale;
  json["angle"] = angle;
  json["rms"] = rms;
  nlohmann::json jm;
  jm.push_back(m[0][0]);
  jm.push_back(m[0][1]);
  jm.push_back(m[0][2]);
  jm.push_back(m[1][0]);
  jm.push_back(m[1][1]);
  jm.push_back(m[1][2]);
  json["m"] = jm;
  return json;
}

std::unique_ptr<BodyCoordinates> BodyCoordinates::fromJson(const nlohmann::json& json)
{
  auto bc = std::unique_ptr<BodyCoordinates>(new BodyCoordinates());
  bc->r = json.value("r",0.0);
  bc->l0 = json.value("l0",0.0);
  bc->b0 = json.value("b0",0.0);
  bc->imgWidth = json.value("imgwidth",0);
  bc->imgHeight = json.value("imgheight",0);
  bc->xNeg = json.value("xneg",false);
  bc->yNeg = json.value("yneg",false);
  bc->scale = json.value("scale",0.0);
  bc->angle = json.value("angle",0.0);
  bc->rms = json.value("rms",0.0);
  auto tmp = json["m"];
  bc->m[0][0] = tmp[0].get<double>();
  bc->m[0][1] = tmp[1].get<double>();
  bc->m[0][2] = tmp[2].get<double>();
  bc->m[1][0] = tmp[3].get<double>();
  bc->m[1][1] = tmp[4].get<double>();
  bc->m[1][2] = tmp[5].get<double>();
  return bc;
}




BodyCoordinates::BodyCoordinates():
  l0(0),
  b0(0),
  r(1),
  xNeg(false),
  yNeg(false),
  scale(1.0),
  angle(0.0),
  rms(0.0),
  m{{1,0,0},{0,1,0}}
{
}

WorldCoordinate BodyCoordinates::toXY0(double l, double b) const
{
  double x = r * cos(b) * sin(l-l0);
  double y = r * (cos(b0)*sin(b) - sin(b0)*cos(b)*cos(l-l0));
  return {.x=x,.y=y};
}

