#include "annotatedimage.h"

AnnotatedImage::AnnotatedImage()
{
}

AnnotatedImage::AnnotatedImage(const QString& filename, const QImage& img):
  filename(filename),
  img(img)
{
}

bool AnnotatedImage::isValid() const
{
  return !img.isNull();
}

QString AnnotatedImage::getFilename() const
{
  return filename;
}

const QImage& AnnotatedImage::getImage() const
{
  return img;
}

Annotations& AnnotatedImage::getAnnotations()
{
  return annotations;
}

const Annotations& AnnotatedImage::getAnnotations() const
{
  return annotations;
}

const ImageMetadata& AnnotatedImage::getMetadata() const
{
  return metadata;
}

void AnnotatedImage::setMetadata(const ImageMetadata& data)
{
  metadata = data;
}



