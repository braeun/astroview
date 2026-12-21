#include "projecteditordialog.h"
#include "ui_projecteditordialog.h"
#include "../project.h"

ProjectEditorDialog::ProjectEditorDialog(Project* project, QWidget *parent):QDialog(parent,Qt::Dialog|Qt::WindowMinMaxButtonsHint|Qt::WindowCloseButtonHint),
  ui(new Ui::ProjectEditorDialog),
  project(project)
{
  ui->setupUi(this);
  ui->nameField->setText(project->getName());
  ui->textEdit->setText(project->getNotes());
}

ProjectEditorDialog::~ProjectEditorDialog()
{
  delete ui;
}

void ProjectEditorDialog::accept()
{
  project->setNotes(ui->textEdit->getText());
  project->setName(ui->nameField->text());
  QDialog::accept();
}

