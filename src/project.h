#ifndef PROJECT_H
#define PROJECT_H

#include "annotation.h"
#include "imagemetadata.h"
#include <QImage>
#include <QString>

class Project
{
public:
  Project(const QString& name);

  QString getName() const;

  void setFilename(const QString& fn);

  QString getFilename() const;

  void setImage(const QString& filename, const QImage& img, const ImageMetadata& data);

  QString getImageFilename() const;

  QImage getImage() const;

  const ImageMetadata& getImageMetadata() const;

  Annotations& getAnnotations();

  const Annotations& getAnnotations() const;

  explicit operator bool() { return !image.isNull(); }

  static const char* suffix;
  static const char* filename_filter;

private:
  QString name;
  QString filename;
  QString imageFilename;
  QImage image;
  ImageMetadata metadata;
  Annotations annotations;
};

#endif // PROJECT_H
