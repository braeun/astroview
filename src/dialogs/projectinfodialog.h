#ifndef PROJECTINFODIALOG_H
#define PROJECTINFODIALOG_H

#include <QDialog>

namespace Ui {
class ProjectInfoDialog;
}

class Project;

class ProjectInfoDialog : public QDialog
{
  Q_OBJECT

public:
  explicit ProjectInfoDialog(Project* project, QWidget *parent = nullptr);
  ~ProjectInfoDialog();

private:
  Ui::ProjectInfoDialog *ui;
};

#endif // PROJECTINFODIALOG_H
