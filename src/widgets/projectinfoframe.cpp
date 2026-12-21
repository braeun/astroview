#include "projectinfoframe.h"
#include "ui_projectinfoframe.h"
#include "../imagemetadata.h"
#include "../imagemetadatatablemodel.h"
#include "../project.h"
#include "../dialogs/imagemetadataentrydialog.h"
#include "../dialogs/projecteditordialog.h"
#include <QMenu>
#include <QMessageBox>

std::vector<const char*> ProjectInfoFrame::standardKeys{
  ImageMetadata::keyObject,
  ImageMetadata::keyDateObs,
  ImageMetadata::keyTimeObs,
  ImageMetadata::keyObserver,
  ImageMetadata::keyTelescope,
  ImageMetadata::keyInstrument,
  ImageMetadata::keyExpTime
};

ProjectInfoFrame::ProjectInfoFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::ProjectInfoFrame)
{
  ui->setupUi(this);
  ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

  tableContextMenu = new QMenu(this);
  tableContextMenu->addAction("New...",this,&ProjectInfoFrame::newEntry);
  tableContextMenu->addAction("Delete Selected...",this,&ProjectInfoFrame::deleteSelected);

  notesContextMenu = ui->notesField->createStandardContextMenu();
  notesContextMenu->addSeparator();
  notesContextMenu->addAction("Open editor...",this,[this](){ editNotes(); });

  connect(ui->tableView,&QTextEdit::customContextMenuRequested,this,&ProjectInfoFrame::tableContextMenuRequested);
  connect(ui->notesField,&QTextEdit::textChanged,this,&ProjectInfoFrame::notesChanged);
  connect(ui->notesField,&QTextEdit::customContextMenuRequested,this,&ProjectInfoFrame::notesContextMenuRequested);
}

ProjectInfoFrame::~ProjectInfoFrame()
{
  delete ui;
}

void ProjectInfoFrame::setProject(Project* p)
{
  QSignalBlocker block(ui->notesField);
  project = p;
  ImageMetadata* data = nullptr;
  if (project)
  {
    data = &project->getImageMetadata();
    ui->notesField->setMarkdown(project->getNotes());
    ui->projectLabel->setText(project->getName());
  }
  else
  {
    ui->notesField->setMarkdown("");
    ui->projectLabel->setText("");
  }
  auto model = new ImageMetadataTableModel(data,this);
  auto oldmodel = ui->tableView->model();
  ui->tableView->setModel(model);
  delete oldmodel;
}



void ProjectInfoFrame::tableContextMenuRequested(const QPoint &pos)
{
  tableContextMenu->popup(ui->tableView->mapToGlobal(pos));
}

void ProjectInfoFrame::notesContextMenuRequested(const QPoint &pos)
{
  notesContextMenu->popup(ui->notesField->mapToGlobal(pos));
}

void ProjectInfoFrame::notesChanged()
{
  if (project)
  {
    project->setNotes(ui->notesField->toMarkdown());
  }
}

void ProjectInfoFrame::editNotes()
{
  ProjectEditorDialog* d = new ProjectEditorDialog(project,this);
  if (d->exec())
  {
    ui->notesField->setMarkdown(project->getNotes());
    ui->projectLabel->setText(project->getName());
  }
  d->deleteLater();
}

void ProjectInfoFrame::newEntry()
{
  auto dlg = new ImageMetadataEntryDialog(this);
  if (dlg->exec())
  {
    QString key = dlg->getKey();
    if (key.isEmpty())
    {
      QMessageBox::warning(this,QApplication::applicationDisplayName(),"Key must not be empty!");
    }
    else
    {
      ImageMetadata::Entry e;
      e.value = dlg->getValue();
      e.comment = dlg->getComment();
      auto model = dynamic_cast<ImageMetadataTableModel*>(ui->tableView->model());
      if (model)
      {
        model->addEntry(key,e);
      }
    }
  }
  dlg->deleteLater();
}

void ProjectInfoFrame::deleteSelected()
{
  auto model = dynamic_cast<ImageMetadataTableModel*>(ui->tableView->model());
  if (model)
  {
    model->deleteEntries(ui->tableView->selectionModel()->selectedRows());
  }
}


