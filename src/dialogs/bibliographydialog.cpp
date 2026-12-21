#include "bibliographydialog.h"
#include "ui_bibliographydialog.h"
#include "importbibliographydialog.h"
#include "../settings.h"
#include "../bib/bibliography.h"
#include "../bib/bibliographytablemodel.h"
#include "../bib/bibentry.h"
#include "../io/io.h"
#include <QClipboard>
#include <QFileDialog>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>

BibliographyDialog::BibliographyDialog(QWidget *parent):QDialog(parent,Qt::Dialog|Qt::WindowMinMaxButtonsHint|Qt::WindowCloseButtonHint),
  ui(new Ui::BibliographyDialog)
{
  ui->setupUi(this);
  ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  model = new BibliographyTableModel(nullptr,this);
  ui->tableView->setModel(model);

  auto exportbtn = ui->buttonBox->addButton("Export...",QDialogButtonBox::ActionRole);
  connect(exportbtn,&QAbstractButton::pressed,this,&BibliographyDialog::exportBibliography);
  auto importbtn = ui->buttonBox->addButton("Import...",QDialogButtonBox::ActionRole);
  connect(importbtn,&QAbstractButton::pressed,this,&BibliographyDialog::importBibliography);

  contextMenu = new QMenu(this);
  contextMenu->addAction("Copy As String",this,&BibliographyDialog::copySelectedAsString);
  contextMenu->addAction("Delete Selected...",this,&BibliographyDialog::deleteSelected);

  connect(ui->tableView,&QTableView::customContextMenuRequested,this,&BibliographyDialog::contextMenuRequested);
  connect(ui->tableView,&QTableView::clicked,this,&BibliographyDialog::entrySelected);
  connect(ui->commitButton,&QAbstractButton::clicked,this,&BibliographyDialog::commitEntry);
  connect(ui->clearButton,&QAbstractButton::clicked,this,&BibliographyDialog::clearInput);
}

BibliographyDialog::~BibliographyDialog()
{
  delete ui;
}

void BibliographyDialog::setBibliography(Bibliography* bib)
{
  if (!bib || bib->isGlobal())
    ui->titleLabel->setText("Bibliography (Global)");
  else
    ui->titleLabel->setText("Bibliography (Project)");
  auto old = ui->tableView->model();
  model = new BibliographyTableModel(bib,this);
  ui->tableView->setModel(model);
  delete old;
}





void BibliographyDialog::contextMenuRequested(const QPoint &pos)
{
  contextMenu->popup(ui->tableView->mapToGlobal(pos));
}

void BibliographyDialog::commitEntry()
{
  if (ui->keyField->text().isEmpty())
  {
    QMessageBox::warning(this,QApplication::applicationDisplayName(),"Key must not be empty!");
    return;
  }
  BibEntry e;
  e.setKey(ui->keyField->text());
  e.setType(static_cast<BibEntry::Type>(ui->typeBox->currentIndex()));
  e.setAuthor(ui->authorField->text());
  e.setTitle(ui->titleField->text());
  e.setJournal(ui->journalField->text());
  e.setVolume(ui->volumeField->text());
  e.setPages(ui->pagesField->text());
  e.setPublisher(ui->publisherField->text());
  e.setYear(ui->yearField->text());
  e.setIsbn(ui->isbnField->text());
  model->addEntry(e);
  if (model->getBibliography() && model->getBibliography()->isGlobal())
  {
    io::writeBibliography(QSettings().value(settings::bib_global_file,"").toString(),model->getBibliography());
  }
}

void BibliographyDialog::clearInput()
{
  ui->keyField->clear();
  ui->typeBox->setCurrentIndex(0);
  ui->authorField->clear();
  ui->titleField->clear();
  ui->journalField->clear();
  ui->volumeField->clear();
  ui->pagesField->clear();
  ui->publisherField->clear();
  ui->yearField->clear();
  ui->isbnField->clear();
}

void BibliographyDialog::entrySelected(const QModelIndex& index)
{
  if (model->getBibliography())
  {
    QString key = model->getBibliography()->getKeys()[index.row()];
    const BibEntry& e = model->getBibliography()->getEntry(key);
    ui->keyField->setText(e.getKey());
    ui->typeBox->setCurrentIndex(e.getType());
    ui->authorField->setText(e.getAuthor());
    ui->titleField->setText(e.getTitle());
    ui->journalField->setText(e.getJournal());
    ui->volumeField->setText(e.getVolume());
    ui->pagesField->setText(e.getPages());
    ui->publisherField->setText(e.getPublisher());
    ui->yearField->setText(e.getYear());
    ui->isbnField->setText(e.getIsbn());
    if (QSettings().value(settings::bib_autocopy_insert,settings::bib_autocopy_insert_value).toBool())
    {
      copySelectedAsString();
    }
  }
}

void BibliographyDialog::copySelectedAsString()
{
  QString txt;
  QString fmt = QSettings().value(settings::bib_format_insert,settings::bib_format_insert_value).toString();
  for (const auto& index : ui->tableView->selectionModel()->selectedRows())
  {
    BibEntry e = model->getBibliography()->getEntry(model->getBibliography()->getKeys()[index.row()]);
    if (!txt.isEmpty()) txt += "\n";
    txt += e.format(fmt);
  }
  QApplication::clipboard()->setText(txt);
}

void BibliographyDialog::deleteSelected()
{
  model->deleteEntries(ui->tableView->selectionModel()->selectedRows());
}

const char* export_filter = "JSON file (*.json)";

void BibliographyDialog::exportBibliography()
{
  if (model && model->getBibliography())
  {
    QString path = QSettings().value(settings::bib_export_path,"").toString();
    QString filter = QSettings().value(settings::bib_export_filter,"").toString();
    QString fn = QFileDialog::getSaveFileName(this,QApplication::applicationDisplayName(),path,export_filter,&filter);
    if (!fn.isNull())
    {
      QSettings().setValue(settings::bib_export_filter,filter);
      QFileInfo info(fn);
      QSettings().setValue(settings::bib_export_path,info.absolutePath());
      io::writeBibliography(fn,model->getBibliography());
    }
  }
}

void BibliographyDialog::importBibliography()
{
  if (model && model->getBibliography())
  {
    auto bib = model->getBibliography();
    QString path = QSettings().value(settings::bib_export_path,"").toString();
    QString filter = QSettings().value(settings::bib_export_filter,"").toString();
    QString fn = QFileDialog::getOpenFileName(this,QApplication::applicationDisplayName(),path,export_filter,&filter);
    if (!fn.isNull())
    {
      QSettings().setValue(settings::bib_export_filter,filter);
      QFileInfo info(fn);
      QSettings().setValue(settings::bib_export_path,info.absolutePath());
      auto newbib = io::readBibliography(fn);
      if (!newbib->isEmpty())
      {
        int newEntries = 0;
        int dupEntries = 0;
        for (const QString& key : bib->getKeys())
        {
          if (bib->containsEntry(key))
            ++dupEntries;
          else
            ++newEntries;
        }
        ImportBibliographyDialog::Mode mode = ImportBibliographyDialog::Ignore;
        if (dupEntries > 0)
        {
          auto dlg = new ImportBibliographyDialog(fn,newEntries,dupEntries,this);
          if (dlg->exec())
          {
            mode = dlg->getMode();
          }
          else
          {
            mode = ImportBibliographyDialog::Cancel;
          }
          dlg->deleteLater();
        }
        if (mode == ImportBibliographyDialog::Cancel)
        {
          return;
        }
        else if (mode == ImportBibliographyDialog::Overwrite)
        {
          for (const auto& [key,entry] : newbib->getEntries())
          {
            bib->addEntry(entry);
          }
        }
        else if (mode == ImportBibliographyDialog::Ignore)
        {
          for (const auto& [key,entry] : newbib->getEntries())
          {
            if (!bib->containsEntry(key)) bib->addEntry(entry);
          }
        }
        if (bib->isGlobal())
        {
          io::writeBibliography(QSettings().value(settings::bib_global_file,"").toString(),bib);
        }
        /* update table: just delete the table model and create a new one */
        setBibliography(bib);
      }
    }
  }
}



