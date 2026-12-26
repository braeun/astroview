#ifndef PROJECT_H
#define PROJECT_H

#include "annotation.h"
#include "imagemetadata.h"
#include "analyze/calibration.h"
#include "bib/bibliography.h"
#include <QImage>
#include <QString>
#include <memory>

class Project
{
public:

  enum Type {
    Generic,
    DeepSky,
    Moon
  };

  Project(const QString& name, Type t);

  void setName(const QString& s);

  QString getName() const;

  void setFilename(const QString& fn);

  QString getFilename() const;

  Type getType() const;

  void setNotes(const QString& s);

  QString getNotes() const;

  void setImage(const QString& filename, const QImage& img, const ImageMetadata& data);

  QString getImageFilename() const;

  QImage getImage() const;

  ImageMetadata& getImageMetadata();

  const ImageMetadata& getImageMetadata() const;

  Annotations& getAnnotations();

  const Annotations& getAnnotations() const;

  Bibliography& getBibliography();

  const Bibliography& getBibliography() const;

  void setCalibration(std::unique_ptr<Calibration> c);

  const Calibration* getCalibration() const;

  explicit operator bool() { return !image.isNull(); }

  static const char* suffix;
  static const char* filename_filter;

private:
  QString name;
  QString filename;
  Type type;
  QString notes;
  QString imageFilename;
  QImage image;
  ImageMetadata metadata;
  Annotations annotations;
  std::unique_ptr<Calibration> calibration;
  Bibliography bib;
};

#endif // PROJECT_H
