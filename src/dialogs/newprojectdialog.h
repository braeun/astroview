#ifndef NEWPROJECTDIALOG_H
#define NEWPROJECTDIALOG_H

#include <QDialog>

namespace Ui {
class NewProjectDialog;
}

class NewProjectDialog : public QDialog
{
  Q_OBJECT

public:
  explicit NewProjectDialog(QWidget *parent = nullptr);
  ~NewProjectDialog();

  QString getName() const;

  QString getPath() const;

  QString getImageFilename() const;

private:
  void browse();

  Ui::NewProjectDialog *ui;
};

#endif // NEWPROJECTDIALOG_H
