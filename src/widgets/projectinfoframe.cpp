#include "projectinfoframe.h"
#include "ui_projectinfoframe.h"
#include "../imagemetadata.h"
#include "../imagemetadatatablemodel.h"
#include "../project.h"
#include "../dialogs/projecteditordialog.h"
#include <QMenu>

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

  contextMenu = ui->notesField->createStandardContextMenu();
  contextMenu->addSeparator();
  contextMenu->addAction("Open editor...",this,[this](){ editNotes(); });

  connect(ui->notesField,&QTextEdit::textChanged,this,&ProjectInfoFrame::notesChanged);
  connect(ui->notesField,&QTextEdit::customContextMenuRequested,this,&ProjectInfoFrame::contextMenuRequested);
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
    ui->notesField->setMarkdown(project->getImageMetadata().getValue(ImageMetadata::keyFreeNotes));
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



void ProjectInfoFrame::contextMenuRequested(const QPoint &pos)
{
  contextMenu->popup(ui->notesField->mapToGlobal(pos));
}

void ProjectInfoFrame::notesChanged()
{
  if (project)
  {
    project->getImageMetadata().setValue(ImageMetadata::keyFreeNotes,ui->notesField->toMarkdown());
  }
}

void ProjectInfoFrame::editNotes()
{
  ProjectEditorDialog* d = new ProjectEditorDialog(project,this);
  if (d->exec())
  {
    ui->notesField->setMarkdown(project->getImageMetadata().getValue(ImageMetadata::keyFreeNotes));
    ui->projectLabel->setText(project->getName());
  }
  d->deleteLater();
}


