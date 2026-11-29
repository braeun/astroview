#include "newprojectdialog.h"
#include "ui_newprojectdialog.h"
#include "../settings.h"
#include "../io/imageiofactory.h"
#include <QFileDialog>
#include <QSettings>


NewProjectDialog::NewProjectDialog(QWidget *parent):QDialog(parent),
  ui(new Ui::NewProjectDialog)
{
  ui->setupUi(this);
  connect(ui->imageBrowseButton,&QPushButton::clicked,this,&NewProjectDialog::browse);
}

NewProjectDialog::~NewProjectDialog()
{
  delete ui;
}

QString NewProjectDialog::getName() const
{
  return ui->nameField->text();
}

Project::Type NewProjectDialog::getType() const
{
  return static_cast<Project::Type>(ui->typeBox->currentIndex());
}


QString NewProjectDialog::getImageFilename() const
{
  return ui->imageFilenameField->text();
}


void NewProjectDialog::browse()
{
  QString path = QSettings().value(settings::io_image_path,settings::io_image_path_value).toString();
  QString fn = QFileDialog::getOpenFileName(this,QApplication::applicationDisplayName(),path,ImageIOFactory::getInstance()->getReadFilters());
  if (!fn.isNull())
  {
    QFileInfo info(fn);
    QSettings().setValue(settings::io_image_path,info.absolutePath());
  }
  ui->imageFilenameField->setText(fn);
}


