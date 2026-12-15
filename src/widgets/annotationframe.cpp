#include "annotationframe.h"
#include "ui_annotationframe.h"
#include "../annotation.h"

AnnotationFrame::AnnotationFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::AnnotationFrame),
  annotation(nullptr)
{
  ui->setupUi(this);
  ui->inputWidget->setDisabled(true);
  connect(ui->notesField,&QPlainTextEdit::textChanged,this,&AnnotationFrame::notesChanged);
  connect(ui->xOffsetField,&QLineEdit::textChanged,this,&AnnotationFrame::xOffsetChanged);
  connect(ui->yOffsetField,&QLineEdit::textChanged,this,&AnnotationFrame::yOffsetChanged);
}

AnnotationFrame::~AnnotationFrame()
{
  delete ui;
}

void AnnotationFrame::setAnnotation(Annotation* a)
{
  QSignalBlocker block(ui->notesField);
  annotation = a;
  if (annotation)
  {
    ui->inputWidget->setEnabled(true);
    ui->notesField->setPlainText(annotation->getNotes());
    ui->xOffsetField->setText(annotation->getXOffsetText().has_value()?QString::number(annotation->getXOffsetText().value()):"");
    ui->yOffsetField->setText(annotation->getYOffsetText().has_value()?QString::number(annotation->getYOffsetText().value()):"");
    ui->annotationLabel->setText(QString::number(annotation->getPosition().x)+","+QString::number(annotation->getPosition().y)+" - "+annotation->getText());
  }
  else
  {
    ui->inputWidget->setDisabled(true);
    ui->notesField->setPlainText("");
    ui->xOffsetField->setText("");
    ui->yOffsetField->setText("");
    ui->annotationLabel->setText("---");
  }
}

void AnnotationFrame::notesChanged()
{
  if (annotation)
  {
    annotation->setNotes(ui->notesField->toPlainText());
    emit annotationChanged();
  }
}

void AnnotationFrame::xOffsetChanged()
{
  if (annotation)
  {
    QString s = ui->xOffsetField->text();
    if (s.isEmpty())
      annotation->setXOffsetText(std::optional<int>());
    else
      annotation->setXOffsetText(std::optional<int>(s.toInt()));
    emit annotationChanged();
  }
}

void AnnotationFrame::yOffsetChanged()
{
  if (annotation)
  {
    QString s = ui->yOffsetField->text();
    if (s.isEmpty())
      annotation->setYOffsetText(std::optional<int>());
    else
      annotation->setYOffsetText(std::optional<int>(s.toInt()));
    emit annotationChanged();
  }
}



