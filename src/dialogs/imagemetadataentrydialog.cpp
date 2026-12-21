#include "imagemetadataentrydialog.h"
#include "ui_imagemetadataentrydialog.h"

ImageMetadataEntryDialog::ImageMetadataEntryDialog(QWidget *parent):QDialog(parent),
  ui(new Ui::ImageMetadataEntryDialog)
{
  ui->setupUi(this);
}

ImageMetadataEntryDialog::~ImageMetadataEntryDialog()
{
  delete ui;
}

QString ImageMetadataEntryDialog::getKey() const
{
  return ui->keyField->text();
}

QString ImageMetadataEntryDialog::getValue() const
{
  return ui->valueField->text();
}

QString ImageMetadataEntryDialog::getComment() const
{
  return ui->commentField->text();
}

