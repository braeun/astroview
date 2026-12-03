#include "layerconfigurationdialog.h"
#include "ui_layerconfigurationdialog.h"
#include "../annotation.h"
#include <QFontDialog>

LayerConfigurationDialog::LayerConfigurationDialog(const AnnotationLayer& layer, QWidget *parent):QDialog(parent),
  ui(new Ui::LayerConfigurationDialog)
{
  ui->setupUi(this);
  ui->nameField->setText(layer.getName());
  ui->colorButton->setColor(layer.getColor());
  font = layer.getFont();
  QString fontdesc = font.family();
  ui->fontButton->setText(fontdesc);
  connect(ui->fontButton,&QPushButton::clicked,this,&LayerConfigurationDialog::selectFont);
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

QFont LayerConfigurationDialog::getFont() const
{
  return font;
}


void LayerConfigurationDialog::selectFont()
{
  bool ok;
  QFont f = QFontDialog::getFont(&ok,font,this,"Select Font");
  if (ok)
  {
    font = f;
    QString fontdesc = font.family();
    ui->fontButton->setText(fontdesc);
  }
}


