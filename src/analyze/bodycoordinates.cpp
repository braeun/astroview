#include "bodycoordinates.h"
#include <spdlog/spdlog.h>
#include <Eigen/Dense>
#include <cmath>
#include <iostream>
#include <sstream>

#undef eigen_assert
#define eigen_assert(x) \
if (!(x)) { throw (std::runtime_error("Put your message here")); }

extern const char* analyseLogger;

BodyCoordinates::BodyCoordinates():
  l0(0),
  b0(0),
  r(1737400.0),
  xNeg(false),
  yNeg(false),
  scale(1.0),
  angle(0.0),
  rms(0.0),
  m{{1,0,0},{0,1,0}}
{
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

std::pair<double,double> BodyCoordinates::toXY(double l, double b) const
{
  auto xy = toXY0(l,b);
  double x = m[0][0] * xy.first + m[0][1] * xy.second + m[0][2];
  double y = m[1][0] * xy.first + m[1][1] * xy.second + m[1][2];
  if (xNeg) x += imgWidth;
  if (yNeg) y *= -1;
  return {x,y};
}

std::pair<double,double> BodyCoordinates::fromXY(double x, double y) const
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
  return {l,b};
}

bool BodyCoordinates::isVisible(double l, double b) const
{
  return sin(b0) * sin(b) + cos(b0) * cos(b) * cos(l-l0) >= 0;
}

bool BodyCoordinates::fitScale(std::vector<std::pair<int,int>>& screenxy, std::vector<std::pair<double,double>>& lb, int w, int  h)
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
  std::vector<std::pair<double,double>> xy;
  for (const auto& p : lb)
  {
    xy.push_back(toXY0(p.first,p.second));
  }
  for (size_t i=0;i<npoints-1;++i)
  {
    if (screenxy[i+1].first != screenxy[i].first)
    {
      xNeg = (screenxy[i+1].first > screenxy[i].first && xy[i+1].first < xy[i].first);
      break;
    }
  }
  for (size_t i=0;i<npoints-1;++i)
  {
    if (screenxy[i+1].second != screenxy[i].second)
    {
      yNeg = (screenxy[1].second > screenxy[0].second && xy[1].second < xy[0].second);
      break;
    }
  }
  std::vector<std::pair<double,double>> sxy;
  for (const auto& p : screenxy)
  {
    double x = p.first;
    if (xNeg) x = x - w;
    double y = p.second;
    if (yNeg) y *= -1;
    sxy.push_back(std::make_pair(x,y));
  }
  Eigen::MatrixXd M(2*npoints,6);
  Eigen::VectorXd b(2*npoints);
  int r = 0;
  for (size_t i=0;i<npoints;++i)
  {
    M(r,0) = xy[i].first;
    M(r,1) = xy[i].second;
    M(r,2) = 1;
    M(r,3) = 0;
    M(r,4) = 0;
    M(r,5) = 0;
    b(r) = sxy[i].first;
    ++r;
    M(r,0) = 0;
    M(r,1) = 0;
    M(r,2) = 0;
    M(r,3) = xy[i].first;
    M(r,4) = xy[i].second;
    M(r,5) = 1;
    b(r) = sxy[i].second;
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
      auto xy = toXY(lb[i].first,lb[i].second);
      double dx = screenxy[i].first - xy.first;
      double dy = screenxy[i].second - xy.second;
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




std::pair<double,double> BodyCoordinates::toXY0(double l, double b) const
{
  double x = r * cos(b) * sin(l-l0);
  double y = r * (cos(b0)*sin(b) - sin(b0)*cos(b)*cos(l-l0));
  return {x,y};
}

