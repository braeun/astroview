#include "annotationiohandler.h"
#include "annotationjsonio.h"
#include <memory>

static std::unique_ptr<AnnotationIOHandler> instance;

AnnotationIOHandler::AnnotationIOHandler()
{
}

AnnotationIOHandler* AnnotationIOHandler::get()
{
  if (!instance)
  {
    instance.reset(new AnnotationJsonIO());
  }
  return instance.get();
}
