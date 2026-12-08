#include "fitbodycoordinatesdialog.h"
#include "ui_fitbodycoordinatesdialog.h"
#include "../coordinates.h"

FitBodyCoordinatesDialog::FitBodyCoordinatesDialog(const QStringList& layers, QWidget *parent):QDialog(parent),
  ui(new Ui::FitBodyCoordinatesDialog)
{
  ui->setupUi(this);
  ui->layerBox->addItems(layers);
  ui->layerBox->setCurrentIndex(0);
}

FitBodyCoordinatesDialog::~FitBodyCoordinatesDialog()
{
  delete ui;
}

int FitBodyCoordinatesDialog::getLayer() const
{
  return ui->layerBox->currentIndex();
}

double FitBodyCoordinatesDialog::getRadius() const
{
  double radius = 0;
  if (ui->radiusOfButton->isChecked())
  {
    switch (ui->bodyBox->currentIndex())
    {
      case 0:
        radius = 1737400.0;
        break;
    }
  }
  else
  {
    radius = ui->radiusField->text().toDouble() * 1000.0;
  }
  return radius;
}

double FitBodyCoordinatesDialog::getL0() const
{
  return coordinates::angleFromString(ui->l0Field->text().toStdString());
}

double FitBodyCoordinatesDialog::getB0() const
{
  return coordinates::angleFromString(ui->b0Field->text().toStdString());
}

