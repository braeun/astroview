#ifndef FITSIO_H
#define FITSIO_H

#include "imageiohandler.h"

namespace CCfits {
class HDU;
}

class FitsIO: public ImageIOHandler
{
public:
  FitsIO(const QString& filename);

  virtual QImage readImage() override;

  virtual ImageMetadata readMetadata() override;

  static QString getFilenameFilter();

  static bool handlesFilename(const QString& filename);

private:
  void read();
  void readHDU(CCfits::HDU* hdu);

  QImage image;
  ImageMetadata metadata;
};

#endif // FITSIO_H
