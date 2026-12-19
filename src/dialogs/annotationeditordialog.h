#ifndef ANNOTATIONEDITORDIALOG_H
#define ANNOTATIONEDITORDIALOG_H

#include <QDialog>

namespace Ui {
class AnnotationEditorDialog;
}

class Annotation;

class AnnotationEditorDialog : public QDialog
{
  Q_OBJECT
public:
  explicit AnnotationEditorDialog(Annotation* annotation, QWidget *parent = nullptr);
  ~AnnotationEditorDialog();

  virtual void accept() override;

private:
  Ui::AnnotationEditorDialog *ui;
  Annotation* annotation;
};

#endif // ANNOTATIONEDITORDIALOG_H
