#ifndef CAPTURE_STRUCTS_H
#define CAPTURE_STRUCTS_H

#include <QDir>
#include <QString>
#include <map>

struct Rect
{
  int x = 0;
  int y = 0;
  int w = 0;
  int h = 0;
};

struct DeviceInfo
{
  QString name;
  QString host;
};

/**
 * @brief Static camera information
 */
struct CameraInfo
{
  QString toString() const;

  QString model = "unknown";
  QString host = "unknown";
  QString driver = "unknown";
  unsigned int maxWidth = 0;   //!< maximum width of the sensor in pixels
  unsigned int maxHeight = 0;  //!< maximum height of the sensor in pixels
  unsigned int bitspp = 0; //!< bits per pixel
  double pixelsize_x = 0; //!< pixel size in m
  double pixelsize_y = 0; //!< pixel size in m
  bool providesVideoStream = false;
};

struct ImageWriterData
{
  enum Format { PNG, JPG, BMP,
                AIMG,
                FITS,
                RAW /* raw data as delivered by the INDI device */
  };

  QDir path;
  QString basename;
  int index = 0;
  Format format = Format::PNG;

  static std::map<Format,QString> extensions;
};


struct ObjectInfo
{
  QString object;
  QString observer;
  QString camera;
  QString telescope;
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
