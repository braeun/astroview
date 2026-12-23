#ifndef CAPTURE_STRUCTS_H
#define CAPTURE_STRUCTS_H

#include <QDir>
#include <QString>

struct Rect
{
  int x = 0;
  int y = 0;
  int w = 0;
  int h = 0;
};

struct Overlay
{
  enum Type { None, Crosshair, Rectangular };

  enum Unit { Pixel, ArcMinutes, ArcSeconds };

  Type type = None;
  double x = 0;
  double y = 0;
  double dx = 100;
  double dy = 100;
  double angle = 0;

};



#endif // STRUCTS_H
