#ifndef PROJECTEDITORDIALOG_H
#define PROJECTEDITORDIALOG_H

#include <QDialog>

namespace Ui {
class ProjectEditorDialog;
}

class Project;

class ProjectEditorDialog : public QDialog
{
  Q_OBJECT

public:
  explicit ProjectEditorDialog(Project* project, QWidget *parent = nullptr);
  ~ProjectEditorDialog();

  virtual void accept() override;

private:
  Ui::ProjectEditorDialog *ui;
  Project* project;
};

#endif // PROJECTEDITORDIALOG_H
