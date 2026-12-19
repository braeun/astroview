#include "projecteditordialog.h"
#include "ui_projecteditordialog.h"
#include "../project.h"

ProjectEditorDialog::ProjectEditorDialog(Project* project, QWidget *parent):QDialog(parent,Qt::Dialog|Qt::WindowMinMaxButtonsHint),
  ui(new Ui::ProjectEditorDialog),
  project(project)
{
  ui->setupUi(this);
  ui->nameField->setText(project->getName());
  ui->textEdit->setText(project->getImageMetadata().getValue(ImageMetadata::keyFreeNotes));
}

ProjectEditorDialog::~ProjectEditorDialog()
{
  delete ui;
}

void ProjectEditorDialog::accept()
{
  project->getImageMetadata().setValue(ImageMetadata::keyFreeNotes,ui->textEdit->getText());
  project->setName(ui->nameField->text());
  QDialog::accept();
}

