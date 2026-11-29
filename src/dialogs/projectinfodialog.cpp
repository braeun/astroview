#include "projectinfodialog.h"
#include "ui_projectinfodialog.h"
#include "../project.h"

ProjectInfoDialog::ProjectInfoDialog(Project* project, QWidget *parent):QDialog(parent),
  ui(new Ui::ProjectInfoDialog)
{
  ui->setupUi(this);
  ui->nameField->setText(project->getName());
  switch (project->getType())
  {
    case Project::Type::Generic:
      ui->typeField->setText("Generic");
      break;
    case Project::Type::DeepSky:
      ui->typeField->setText("Deep Sky");
      break;
    case Project::Type::Moon:
      ui->typeField->setText("Moon");
      break;
  }
  ui->filenameField->setText(project->getFilename());
  ui->imageFileField->setText(project->getImageFilename());
}

ProjectInfoDialog::~ProjectInfoDialog()
{
  delete ui;
}

