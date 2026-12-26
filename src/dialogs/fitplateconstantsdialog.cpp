#include "fitplateconstantsdialog.h"
#include "ui_fitplateconstantsdialog.h"
#include <cmath>

FitPlateConstantsDialog::FitPlateConstantsDialog(const QStringList& layers, QWidget *parent):QDialog(parent),
  ui(new Ui::FitPlateConstantsDialog)
{
  ui->setupUi(this);
  ui->layerBox->addItems(layers);
  ui->layerBox->setCurrentIndex(0);
}

FitPlateConstantsDialog::~FitPlateConstantsDialog()
{
  delete ui;
}

int FitPlateConstantsDialog::getLayer() const
{
  return ui->layerBox->currentIndex();
}

double FitPlateConstantsDialog::getPixelSize() const
{
  bool ok;
  double s = ui->pixelSizeField->text().toDouble(&ok) * 1.0E-6;
  if (ok) return s;
  return std::nan("");
}

