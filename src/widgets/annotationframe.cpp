#include "annotationframe.h"
#include "ui_annotationframe.h"
#include "../annotation.h"
#include "../dialogs/annotationeditordialog.h"
#include <QMenu>

AnnotationFrame::AnnotationFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::AnnotationFrame),
  annotation(nullptr)
{
  ui->setupUi(this);
  ui->inputWidget->setDisabled(true);

  contextMenu = ui->notesField->createStandardContextMenu();
  contextMenu->addSeparator();
  contextMenu->addAction("Open editor...",this,[this](){ editNotes(); });

  connect(ui->notesField,&QTextEdit::textChanged,this,&AnnotationFrame::notesChanged);
  connect(ui->notesField,&QTextEdit::customContextMenuRequested,this,&AnnotationFrame::contextMenuRequested);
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
    ui->notesField->setMarkdown(annotation->getNotes());
    ui->xOffsetField->setText(annotation->getXOffsetText().has_value()?QString::number(annotation->getXOffsetText().value()):"");
    ui->yOffsetField->setText(annotation->getYOffsetText().has_value()?QString::number(annotation->getYOffsetText().value()):"");
    ui->annotationLabel->setText(QString::number(annotation->getPosition().x)+","+QString::number(annotation->getPosition().y)+" - "+annotation->getText());
  }
  else
  {
    ui->inputWidget->setDisabled(true);
    ui->notesField->setMarkdown("");
    ui->xOffsetField->setText("");
    ui->yOffsetField->setText("");
    ui->annotationLabel->setText("---");
  }
}



void AnnotationFrame::contextMenuRequested(const QPoint &pos)
{
  contextMenu->popup(ui->notesField->mapToGlobal(pos));
}

void AnnotationFrame::notesChanged()
{
  if (annotation)
  {
    annotation->setNotes(ui->notesField->toMarkdown());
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

void AnnotationFrame::editNotes()
{
  AnnotationEditorDialog* d = new AnnotationEditorDialog(annotation,this);
  if (d->exec())
  {
    ui->notesField->setMarkdown(annotation->getNotes());
    emit annotationChanged();
  }
  d->deleteLater();
}



