#include "textinfodialog.h"
#include "ui_textinfodialog.h"

TextInfoDialog::TextInfoDialog(QWidget *parent) :
  QDialog(parent),
  ui(new Ui::TextInfoDialog)
{
  ui->setupUi(this);
}

TextInfoDialog::~TextInfoDialog()
{
  delete ui;
}

void TextInfoDialog::setTitle(const QString &title)
{
  ui->titleLabel->setText(title);
}

void TextInfoDialog::setText(const QString &text)
{
  ui->textArea->setPlainText(text);
}
