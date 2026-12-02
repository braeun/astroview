#include "layerconfigurationdialog.h"
#include "ui_layerconfigurationdialog.h"
#include "../annotation.h"

LayerConfigurationDialog::LayerConfigurationDialog(const AnnotationLayer& layer, QWidget *parent):QDialog(parent),
  ui(new Ui::LayerConfigurationDialog)
{
  ui->setupUi(this);
  ui->nameField->setText(layer.getName());
  ui->colorButton->setColor(layer.getColor());
}

LayerConfigurationDialog::~LayerConfigurationDialog()
{
  delete ui;
}

QString LayerConfigurationDialog::getName() const
{
  return ui->nameField->text();
}

QColor LayerConfigurationDialog::getColor() const
{
  return ui->colorButton->color();
}


