#include "bibliographydialog.h"
#include "ui_bibliographydialog.h"
#include "../bib/bibliography.h"
#include "../bib/bibliographytablemodel.h"
#include "../bib/bibentry.h"
#include <QClipboard>
#include <QMenu>

BibliographyDialog::BibliographyDialog(QWidget *parent):QDialog(parent),
  ui(new Ui::BibliographyDialog),
  bib(nullptr)
{
  ui->setupUi(this);
  ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  model = new BibliographyTableModel(bib,this);
  ui->tableView->setModel(model);

  contextMenu = new QMenu(this);
  contextMenu->addAction("Copy As String",this,&BibliographyDialog::copySelectedAsString);
  contextMenu->addAction("Delete Selected...",this,&BibliographyDialog::deleteSelected);

  connect(ui->tableView,&QTableView::customContextMenuRequested,this,&BibliographyDialog::contextMenuRequested);
  connect(ui->tableView,&QTableView::clicked,this,&BibliographyDialog::entrySelected);
  connect(ui->commitButton,&QAbstractButton::clicked,this,&BibliographyDialog::commitEntry);
}

BibliographyDialog::~BibliographyDialog()
{
  delete ui;
}

void BibliographyDialog::setBibliography(Bibliography* bib)
{
  this->bib = bib;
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
}

void BibliographyDialog::entrySelected(const QModelIndex& index)
{
  if (bib)
  {
    QString key = bib->getKeys()[index.row()];
    const BibEntry& e = bib->getEntry(key);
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
  }
}

void BibliographyDialog::copySelectedAsString()
{
  QString txt;
  for (const auto& index : ui->tableView->selectionModel()->selectedRows())
  {
    BibEntry e = bib->getEntry(bib->getKeys()[index.row()]);
    if (!txt.isEmpty()) txt += "\n";
    txt += e.getAuthor();
    txt += ", " + e.getTitle();
    txt += " ";
  }
  QApplication::clipboard()->setText(txt);
}

void BibliographyDialog::deleteSelected()
{
  model->deleteEntries(ui->tableView->selectionModel()->selectedRows());
}
