#ifndef ANNOTATIONEDITORDIALOG_H
#define ANNOTATIONEDITORDIALOG_H

#ifdef HAVE_QSCINTILLA
#include "Qsci/qsciscintilla.h"
#else
#include <QPlainTextEdit>
#endif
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
#ifdef HAVE_QSCINTILLA
  QsciScintilla* editor;
  int il1;
  int il2;
  int ic1;
  int ic2;
#else
  QPlainTextEdit* editor;
  QString s;
  bool reverse;
  bool casesens;
  bool words;
#endif
};

#endif // ANNOTATIONEDITORDIALOG_H
