#ifndef ANNOTATIONIOHANDLER_H
#define ANNOTATIONIOHANDLER_H

#include <QString>

class Annotations;

class AnnotationIOHandler
{
public:
  AnnotationIOHandler();
  virtual ~AnnotationIOHandler() = default;

  virtual bool write(const QString& imgFilename, const Annotations& annotations) = 0;

  virtual bool read(const QString& imgFilename, Annotations& annotations) = 0;

  static AnnotationIOHandler* get();

};

#endif // ANNOTATIONIOHANDLER_H
