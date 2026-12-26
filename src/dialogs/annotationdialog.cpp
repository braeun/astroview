#include "annotationdialog.h"
#include "ui_annotationdialog.h"
#include "../coordinates.h"

AnnotationDialog::AnnotationDialog(Project::Type projectType, const Annotation& a, QWidget *parent):QDialog(parent),
  ui(new Ui::AnnotationDialog),
  projectType(projectType)
{
  ui->setupUi(this);
  ui->xLabel->setText(QString::number(a.getPosition().x));
  ui->yLabel->setText(QString::number(a.getPosition().y));
  ui->textField->setText(a.getText());
  ui->notesField->setPlainText(a.getNotes());
  switch (projectType)
  {
    case Project::Moon:
      ui->xWorldLabel->setText("Lo:");
      ui->yWorldLabel->setText("La:");
      break;
    case Project::DeepSky:
      ui->xWorldLabel->setText("RA:");
      ui->yWorldLabel->setText("De:");
      break;
    default:
      break;
  }

  auto c = a.getCoordinate();
  if (c.has_value())
  {
    ui->xWorldField->setText(QString::fromStdString(coordinates::angleToString(c.value().x,1)));
    ui->yWorldField->setText(QString::fromStdString(coordinates::angleToString(c.value().y,1)));
  }
}

AnnotationDialog::~AnnotationDialog()
{
  delete ui;
}

QString AnnotationDialog::getText() const
{
  return ui->textField->text();
}

QString AnnotationDialog::getNotes() const
{
  return ui->notesField->toPlainText();
}

std::optional<WorldCoordinate> AnnotationDialog::getCoordinate() const
{
  if (ui->xWorldField->text().isEmpty() || ui->yWorldField->text().isEmpty())
  {
    return std::optional<WorldCoordinate>();
  }
  WorldCoordinate c;
  if (projectType == Project::DeepSky)
  {
    c.x = coordinates::hourAngleFromString(ui->xWorldField->text().toStdString());
  }
  else
  {
    c.x = coordinates::angleFromString(ui->xWorldField->text().toStdString());
  }
  c.y = coordinates::angleFromString(ui->yWorldField->text().toStdString());
  return c;
}

