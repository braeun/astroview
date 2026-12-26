#ifndef BODYCOORDINATES_H
#define BODYCOORDINATES_H

#include "calibration.h"
#include <vector>

class BodyCoordinates: public Calibration
{
public:
  BodyCoordinates(double radius, double l0=0.0, double b0=0.0);

  virtual std::string getId() const override;

  double getL0() const;

  [[deprecated]]
  void setL0(double v);

  double getB0() const;

  [[deprecated]]
  void setB0(double v);

  double getR() const;

  [[deprecated]]
  void setR(double v);

  int getImgWidth() const;

  [[deprecated]]
  void setImgWidth(int w);

  int getImgHeight() const;

  [[deprecated]]
  void setImgHeight(int h);

  bool getXNeg() const;

  void setXNeg(bool flag);

  bool getYNeg() const;

  void setYNeg(bool flag);

  double getScale() const;

  [[deprecated]]
  void setScale(double v);

  double getAngle() const;

  [[deprecated]]
  void setAngle(double v);

  double getRms() const;

  [[deprecated]]
  void setRms(double v);

  const std::vector<std::vector<double>>& getM() const;

  [[deprecated]]
  void setM(const std::vector<std::vector<double>>& v);

  virtual PixelCoordinate toXY(double l, double b) const override;

  virtual WorldCoordinate fromXY(double x, double y) const override;

  bool isVisible(double l, double b) const override;

  /**
   * @brief fitScale
   * @param screenxy list of pixel coordinates
   * @param lb list of real world coordinates
   * @param w width of image
   * @param h height of image
   */
  bool fitScale(std::vector<PixelCoordinate>& screenxy, std::vector<WorldCoordinate>& lb, int w, int  h);

  virtual QString getInfo() const override;

  virtual nlohmann::json toJson() const override;

  static std::unique_ptr<BodyCoordinates> fromJson(const nlohmann::json& json);

  static const char* ID;

private:
  BodyCoordinates();
  WorldCoordinate toXY0(double l, double b) const;

  double l0;
  double b0;
  double r;
  int imgWidth;
  int imgHeight;
  bool xNeg;
  bool yNeg;
  double scale;
  double angle;
  double rms;
  /*
   * 2D transformation matrix - maps the xy-coordinates of the orthographic
   * projection in meters to the pixels in the image
   *
   * | a11 a12 tx |
   * | a21 a22 ty |
   *
   * The 'a' coefficients represent the scale 's' and rotation angle 'b':
   * a11 = s * cos(b)
   * a12 = s * (-sin(b))
   * a21 = s * sin(b)
   * a22 = s * cos(b)
   *
   * 'tx' and 'ty' are the translation of the origin.
   */
  std::vector<std::vector<double>> m;
};

#endif // BODYCOORDINATES_H
