#ifndef IOHANDLER_H
#define IOHANDLER_H

#include "../imagemetadata.h"
#include <QImage>
#include <QString>
#include <memory>

class ImageIOHandler
{
public:
  ImageIOHandler(const QString& filename);
  virtual ~ImageIOHandler();

  virtual QImage readImage() = 0;

  virtual ImageMetadata readMetadata() = 0;

protected:
  QString filename;

};

#endif // IOHANDLER_H
