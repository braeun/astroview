#ifndef CALIBRATION_H
#define CALIBRATION_H

#include "../coordinates.h"
#include "../io/json_fwd.hpp"
#include <QString>

class Calibration
{
public:
  Calibration();

  virtual std::string getId() const = 0;

  virtual PixelCoordinate toXY(double l, double b) const = 0;

  virtual WorldCoordinate fromXY(double x, double y) const = 0;

  virtual nlohmann::json toJson() const = 0;

  virtual bool isVisible(double l, double b) const;

  virtual QString getInfo() const;

};

#endif // CALIBRATION_H
