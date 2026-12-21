#include "annotationeditordialog.h"
#include "ui_annotationeditordialog.h"
#include "../annotation.h"

AnnotationEditorDialog::AnnotationEditorDialog(Annotation* annotation, QWidget *parent):QDialog(parent,Qt::Dialog|Qt::WindowMinMaxButtonsHint|Qt::WindowCloseButtonHint),
  ui(new Ui::AnnotationEditorDialog),
  annotation(annotation)
{
  ui->setupUi(this);
  ui->titleLabel->setText(annotation->getText());
  ui->textEdit->setText(annotation->getNotes());
}

AnnotationEditorDialog::~AnnotationEditorDialog()
{
  delete ui;
}

void AnnotationEditorDialog::accept()
{
  annotation->setNotes(ui->textEdit->getText());
  QDialog::accept();
}

