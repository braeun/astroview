#include "aboutdialog.h"
#include "ui_aboutdialog.h"

AboutDialog::AboutDialog(QWidget *parent) :
  QDialog(parent),
  ui(new Ui::AboutDialog)
{
  ui->setupUi(this);
  ui->versionLabel->setText("Version "+QApplication::applicationVersion());
  ui->releaseLabel->setText(QString("Release ")+__DATE__);
}

AboutDialog::~AboutDialog()
{
  delete ui;
}
