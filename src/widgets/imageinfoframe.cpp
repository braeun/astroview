#include "imageinfoframe.h"
#include "ui_imageinfoframe.h"
#include "../imagemetadata.h"
#include "../imagemetadatatablemodel.h"

std::vector<const char*> ImageInfoFrame::standardKeys{
  ImageMetadata::keyObject,
  ImageMetadata::keyDateObs,
  ImageMetadata::keyTimeObs,
  ImageMetadata::keyObserver,
  ImageMetadata::keyTelescope,
  ImageMetadata::keyInstrument,
  ImageMetadata::keyExpTime
};


ImageInfoFrame::ImageInfoFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::ImageInfoFrame)
{
  ui->setupUi(this);
  connect(ui->notesField,&QPlainTextEdit::textChanged,this,&ImageInfoFrame::notesChanged);
}

ImageInfoFrame::~ImageInfoFrame()
{
  delete ui;
}

void ImageInfoFrame::setData(ImageMetadata* data)
{
  QSignalBlocker block(ui->notesField);
  this->data = data;
  auto model = new ImageMetadataTableModel(data,this);
  auto oldmodel = ui->tableView->model();
  ui->tableView->setModel(model);
  delete oldmodel;
  if (data)
  {
    ui->notesField->setPlainText(data->getValue(ImageMetadata::keyFreeNotes));
  }
}




void ImageInfoFrame::notesChanged()
{
  if (data)
  {
    data->setValue(ImageMetadata::keyFreeNotes,ui->notesField->toPlainText());
  }
}

