#ifndef PLATECONSTANTS_H
#define PLATECONSTANTS_H

#include "calibration.h"
#include <string>
#include <vector>

class PlateConstants: public Calibration
{
public:
  PlateConstants();

  virtual std::string getId() const override;

  double getFocalLength() const;

  double getFocalLengthStddev() const;

  virtual WorldCoordinate fromXY(double x, double y) const override;

  virtual PixelCoordinate toXY(double l, double b) const override;

  virtual bool isVisible(double l, double b) const override;

  /**
   * @brief fit
   * @param screenxy list of pixel coordinates
   * @param lb list of real world coordinates
   * @param w width of image
   * @param h height of image
   */
  bool fit(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb, int w, int  h, double pixelsize);

  virtual QString getInfo() const override;

  virtual nlohmann::json toJson() const override;

  static std::unique_ptr<PlateConstants> fromJson(const nlohmann::json& json);

  static const char* ID;

private:
  void calculateFocalLength(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb, double pixelsize);
  WorldCoordinate toStandard(const WorldCoordinate& c) const;
  WorldCoordinate fromStandard(const WorldCoordinate& s) const;
  bool fitPlateConstants(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb);

  int imgWidth;
  int imgHeight;
  double focalLength;
  double focalLength_stddev;
  std::string focalLength_unit;
  double ra0;
  double de0;
  double constants[6];
  double rms;

};

#endif // PLATECONSTANTS_H
