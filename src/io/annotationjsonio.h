#ifndef ANNOTATIONJSONIO_H
#define ANNOTATIONJSONIO_H

#include "annotationiohandler.h"

class AnnotationJsonIO: public AnnotationIOHandler
{
public:
  AnnotationJsonIO();
  virtual ~AnnotationJsonIO() = default;

  virtual bool write(const QString& imgFilename, const Annotations& annotations) override;

  virtual bool read(const QString& imgFilename, Annotations& annotations) override;


};

#endif // ANNOTATIONJSONIO_H
