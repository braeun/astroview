#include "selectlayerdialog.h"
#include "ui_selectlayerdialog.h"
#include "../annotation.h"

SelectLayerDialog::SelectLayerDialog(const Annotations* annotations, QWidget *parent):QDialog(parent),
  ui(new Ui::SelectLayerDialog)
{
  ui->setupUi(this);
  for (size_t index=0;index<annotations->getLayerCount();++index)
  {
    ui->layerBox->addItem(annotations->getLayer(index).getName());
  }
}

SelectLayerDialog::~SelectLayerDialog()
{
  delete ui;
}

int SelectLayerDialog::getLayer() const
{
  return ui->layerBox->currentIndex();
}
