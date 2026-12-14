#include "metadatatablewidget.h"
#include "ui_metadatatablewidget.h"
#include "../imagemetadata.h"
#include "../imagemetadatatablemodel.h"

std::vector<const char*> MetadataTableWidget::standardKeys{
  ImageMetadata::keyObject,
  ImageMetadata::keyDateObs,
  ImageMetadata::keyTimeObs,
  ImageMetadata::keyObserver,
  ImageMetadata::keyTelescope,
  ImageMetadata::keyInstrument,
  ImageMetadata::keyExpTime
};

MetadataTableWidget::MetadataTableWidget(QWidget *parent):QWidget(parent),
  ui(new Ui::MetadataTableWidget)
{
  ui->setupUi(this);
  connect(ui->notesField,&QPlainTextEdit::textChanged,this,&MetadataTableWidget::notesChanged);
}

MetadataTableWidget::~MetadataTableWidget()
{
  delete ui;
}

void MetadataTableWidget::setData(ImageMetadata* data)
{
  this->data = data;
  auto model = new ImageMetadataTableModel(data,this);
  auto oldmodel = ui->tableView->model();
  ui->tableView->setModel(model);
  delete oldmodel;
  ui->notesField->setPlainText(data->getValue(ImageMetadata::keyFreeNotes));
}




void MetadataTableWidget::notesChanged()
{
  if (data)
  {
    data->setValue(ImageMetadata::keyFreeNotes,ui->notesField->toPlainText());
  }
}

