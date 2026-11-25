#ifndef BODYCOORDINATES_H
#define BODYCOORDINATES_H

#include <utility>
#include <vector>

class BodyCoordinates
{
public:
  BodyCoordinates();

  double getL0() const;

  void setL0(double v);

  double getB0() const;

  void setB0(double v);

  double getR() const;

  void setR(double v);

  std::pair<double,double> toXY(double l, double b);

  std::pair<double,double> fromXY(double x, double y);

  /**
   * @brief fitScale
   * @param screenxy list of pixel coordinates
   * @param lb list of real world coordinates
   * @param w width of image
   * @param h height of image
   */
  void fitScale(std::vector<std::pair<int,int>>& screenxy, std::vector<std::pair<double,double>>& lb, int w, int  h);

private:
  std::pair<double,double> toXY0(double l, double b);

  double l0;
  double b0;
  double r;
  int imgWidth;
  int imgHeight;
  bool xNeg;
  bool yNeg;
  // double scale;
  // double scaleStddev;
  // double x0;
  // double x0Stddev;
  // double y0;
  // double y0Stddev;
  // double a;
  // double aStddev;
  /*
   * 2D transformation matrix:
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
  double m[2][3];
};

#endif // BODYCOORDINATES_H
