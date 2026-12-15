#include "importbibliographydialog.h"
#include "ui_importbibliographydialog.h"
#include <QPushButton>

ImportBibliographyDialog::ImportBibliographyDialog(const QString& fn, int newEntries, int dupEntries, QWidget *parent):QDialog(parent),
  ui(new Ui::ImportBibliographyDialog),
  mode(Cancel)
{
  ui->setupUi(this);
  ui->filenameLabel->setText(fn);
  ui->newEntryLabel->setText(QString::number(newEntries));
  ui->duplicateEntryLabel->setText(QString::number(dupEntries));
  auto savebtn = ui->buttonBox->addButton("Ignore",QDialogButtonBox::ActionRole);
  connect(savebtn,&QAbstractButton::pressed,this,[this](){ execute(Mode::Ignore); });
  auto loadbtn = ui->buttonBox->addButton("Overwrite",QDialogButtonBox::ActionRole);
  connect(loadbtn,&QAbstractButton::pressed,this,[this](){ execute(Mode::Overwrite); });
}

ImportBibliographyDialog::~ImportBibliographyDialog()
{
  delete ui;
}

ImportBibliographyDialog::Mode ImportBibliographyDialog::getMode() const
{
  return mode;
}

void ImportBibliographyDialog::execute(Mode m)
{
  mode = m;
  accept();
}
