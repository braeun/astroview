#ifndef ANNOTATIONFRAME_H
#define ANNOTATIONFRAME_H

#include <QFrame>

class Annotation;

namespace Ui {
class AnnotationFrame;
}

class AnnotationFrame : public QFrame
{
  Q_OBJECT
public:
  explicit AnnotationFrame(QWidget *parent = nullptr);
  ~AnnotationFrame();

  void setAnnotation(Annotation* a);

signals:
  void annotationChanged();

private:
  void notesChanged();
  void xOffsetChanged();
  void yOffsetChanged();

  Ui::AnnotationFrame *ui;
  Annotation* annotation;
};

#endif // ANNOTATIONFRAME_H
