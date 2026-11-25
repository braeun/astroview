#ifndef ANNOTATEDIMAGE_H
#define ANNOTATEDIMAGE_H

#include "annotation.h"
#include "imagemetadata.h"
#include <QImage>

class [[deprecated]] AnnotatedImage
{
public:
  AnnotatedImage();
  AnnotatedImage(const QString& filename, const QImage& img);

  bool isValid() const;

  QString getFilename() const;

  const QImage& getImage() const;

  Annotations& getAnnotations();

  const Annotations& getAnnotations() const;

  const ImageMetadata& getMetadata() const;

  void setMetadata(const ImageMetadata& data);

  explicit operator bool() { return isValid(); }

private:
  QString filename;
  QImage img;
  Annotations annotations;
  ImageMetadata metadata;
};

#endif // IMAGE_H
