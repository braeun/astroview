#ifndef FITSIO_H
#define FITSIO_H

#include "imageiohandler.h"
#include <map>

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

  static std::map<QString,QString> keyTranslations;
};

#endif // FITSIO_H
