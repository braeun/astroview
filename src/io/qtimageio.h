#ifndef QTIMAGEIO_H
#define QTIMAGEIO_H

#include "imageiohandler.h"

class QtImageIO: public ImageIOHandler
{
public:
  QtImageIO(const QString& filename);

  virtual QImage readImage() override;

  virtual ImageMetadata readMetadata() override;

  static QString getFilenameFilter();

  static bool handlesFilename(const QString& filename);

private:
  void read();
#ifdef HAVE_EXIV2
  static void readExif(QString filename, ImageMetadata* data);
  static void writeExif(QString filename, const ImageMetadata& img);
#endif

  QImage image;
  ImageMetadata metadata;
};

#endif // QTIMAGEIO_H
