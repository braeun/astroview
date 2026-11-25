#ifndef ANNOTATIONDIALOG_H
#define ANNOTATIONDIALOG_H

#include "../annotation.h"
#include <QDialog>

class Annotation;

namespace Ui { class AnnotationDialog; }

class AnnotationDialog : public QDialog
{
  Q_OBJECT
public:
  explicit AnnotationDialog(const Annotation& a, QWidget *parent = nullptr);
  ~AnnotationDialog();

  QString getText() const;

  QString getNotes() const;

  std::optional<WorldCoordinate> getCoordinate() const;

private:
  Ui::AnnotationDialog *ui;
};

#endif // ANNOTATIONDIALOG_H
