#ifndef ANNOTATIONFRAME_H
#define ANNOTATIONFRAME_H

#include <QFrame>

class Annotation;
class QMenu;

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
  void contextMenuRequested(const QPoint &pos);
  void notesChanged();
  void xOffsetChanged();
  void yOffsetChanged();
  void editNotes();

  Ui::AnnotationFrame *ui;
  Annotation* annotation;
  QMenu* contextMenu;
};

#endif // ANNOTATIONFRAME_H
