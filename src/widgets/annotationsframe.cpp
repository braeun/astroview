#include "annotationsframe.h"
#include "ui_annotationsframe.h"
#include "../annotation.h"
#include "../coordinates.h"
#include "../dialogs/annotationeditordialog.h"
#include "../dialogs/layerconfigurationdialog.h"
#include "../dialogs/selectlayerdialog.h"
#include <QCheckBox>
#include <QInputDialog>
#include <QMenu>
#include <QMessageBox>

static const int max_layer_menu = 5;

AnnotationsFrame::AnnotationsFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::AnnotationsFrame),
  currentLayer(-1),
  currentRow(-1)
{
  ui->setupUi(this);
  ui->annotationsTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

  contextMenu = new QMenu(this);
  contextMenu->addAction("Edit Selected...",this,&AnnotationsFrame::editSelected);
  contextMenu->addAction("Delete Selected...",this,&AnnotationsFrame::deleteSelected);
  QMenu* moveMenu = new QMenu("Move To");
  for (int i=0;i<max_layer_menu;++i)
  {
    QAction* a = moveMenu->addAction("",this,[this,i](){ moveSelectedTo(i); });
    a->setDisabled(true);
    a->setVisible(false);
    moveActions.push_back(a);
  }
  moveMenu->addSeparator();
  moveMenu->addAction("Other...",this,[this](){ moveSelectedTo(-1); });
  contextMenu->addMenu(moveMenu);
  QMenu* copyMenu = new QMenu("Copy To");
  for (int i=0;i<max_layer_menu;++i)
  {
    QAction* a = copyMenu->addAction("",this,[this,i](){ copySelectedTo(i); });
    a->setDisabled(true);
    a->setVisible(false);
    copyActions.push_back(a);
  }
  copyMenu->addSeparator();
  copyMenu->addAction("Other...",this,[this](){copySelectedTo(-1); });
  contextMenu->addMenu(copyMenu);

  connect(ui->layerListWidget,&QListWidget::currentRowChanged,this,&AnnotationsFrame::layerChanged);
  connect(ui->annotationsTableWidget,&QTableWidget::customContextMenuRequested,this,&AnnotationsFrame::contextMenuRequested);
  connect(ui->annotationsTableWidget,&QTableWidget::cellChanged,this,&AnnotationsFrame::cellChanged);
  connect(ui->annotationsTableWidget,&QTableWidget::cellClicked,this,&AnnotationsFrame::cellClicked);
  connect(ui->addLayerButton,&QPushButton::clicked,this,&AnnotationsFrame::addLayer);
  connect(ui->delLayerButton,&QPushButton::clicked,this,&AnnotationsFrame::removeLayer);
  connect(ui->layerConfigButton,&QPushButton::clicked,this,&AnnotationsFrame::configureLayer);
  connect(ui->layerListWidget,&QListWidget::itemChanged,this,&AnnotationsFrame::toggleActive);
}

AnnotationsFrame::~AnnotationsFrame()
{
  delete ui;
}

void AnnotationsFrame::setAnnotations(Project::Type type, Annotations* a)
{
  projectType = type;
  annotations = a;
  update();
}

void AnnotationsFrame::update()
{
  QSignalBlocker block(ui->layerListWidget);
  for (QAction* a : moveActions)
  {
    a->setDisabled(true);
    a->setVisible(false);
  }
  for (QAction* a : copyActions)
  {
    a->setDisabled(true);
    a->setVisible(false);
  }
  int layer = ui->layerListWidget->currentRow();
  if (layer < 0) layer = 0;
  ui->layerListWidget->clear();
  if (annotations)
  {
    for (size_t index=0;index<annotations->getLayerCount();++index)
    {
      QListWidgetItem *item= new QListWidgetItem(annotations->getLayer(index).getName());
      item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
      item->setCheckState(annotations->getLayer(index).isActive()?Qt::Checked:Qt::Unchecked);
      ui->layerListWidget->addItem(item);
//      ui->layerListWidget->addItem(annotations->getLayer(index).getName());
      if (index < max_layer_menu)
      {
        QAction* a;
        a = moveActions[index];
        a->setText(annotations->getLayer(index).getName());
        a->setDisabled(index==layer);
        a->setVisible(true);
        a = copyActions[index];
        a->setText(annotations->getLayer(index).getName());
        a->setDisabled(index==layer);
        a->setVisible(true);
      }
    }
    if (layer >= 0 && layer < annotations->getLayerCount())
    {
      ui->layerListWidget->setCurrentRow(layer);
    }
  }
  layerChanged();
}

int AnnotationsFrame::getSelectedLayer() const
{
  return ui->layerListWidget->currentRow();
}




void AnnotationsFrame::toggleActive(QListWidgetItem *item)
{
  if (annotations && item)
  {
    int index = ui->layerListWidget->row(item);
    AnnotationLayer& layer = annotations->getLayer(index);
    layer.setActive(item->checkState()==Qt::Checked);
    emit annotationsChanged();
  }
}

void AnnotationsFrame::addLayer()
{
  QString name = QInputDialog::getText(this,QApplication::applicationDisplayName(),"New layer name:");
  if (!name.isEmpty())
  {
    annotations->addLayer(name);
    update();
    ui->layerListWidget->setCurrentRow(annotations->getLayerCount()-1);
    emit annotationsChanged();
  }
}

void AnnotationsFrame::removeLayer()
{
  if (annotations->getLayerCount() == 1)
  {
    QMessageBox::information(this,QApplication::applicationDisplayName(),"The last layer cannot be removed!");
    return;
  }
  int index = ui->layerListWidget->currentRow();
  annotations->removeLayer(index);
  update();
  emit annotationsChanged();
}

void AnnotationsFrame::configureLayer()
{
  int index = ui->layerListWidget->currentRow();
  LayerConfigurationDialog* d = new LayerConfigurationDialog(annotations->getLayer(index),this);
  if (d->exec())
  {
    AnnotationLayer& layer = annotations->getLayer(index);
    layer.setName(d->getName());
    layer.setColor(d->getColor());
    layer.setFont(d->getFont());
    update();
    emit annotationsChanged();
  }
}

void AnnotationsFrame::contextMenuRequested(const QPoint &pos)
{
  contextMenu->popup(ui->annotationsTableWidget->mapToGlobal(pos));
}

void AnnotationsFrame::layerChanged()
{
  QSignalBlocker block(ui->annotationsTableWidget);
  emit annotationSelected(-1,-1);
  ui->annotationsTableWidget->clearContents();
  if (annotations)
  {
    currentLayer = ui->layerListWidget->currentRow();
    if (currentLayer >= 0)
    {
      const AnnotationLayer& layer = annotations->getLayer(currentLayer);
      if (projectType == Project::Type::DeepSky)
      {
        ui->annotationsTableWidget->horizontalHeaderItem(2)->setText("RA");
        ui->annotationsTableWidget->horizontalHeaderItem(3)->setText("De");
      }
      else
      {
        ui->annotationsTableWidget->horizontalHeaderItem(2)->setText("Lo");
        ui->annotationsTableWidget->horizontalHeaderItem(3)->setText("La");
      }
      // ui->activeBox->setChecked(layer.isActive());
      ui->annotationsTableWidget->setRowCount(layer.size());
      int row = 0;
      for (const Annotation& a : layer.getAll())
      {
        ui->annotationsTableWidget->setItem(row,0,new QTableWidgetItem(QString::number(a.getPosition().x)));
        ui->annotationsTableWidget->setItem(row,1,new QTableWidgetItem(QString::number(a.getPosition().y)));
        if (projectType == Project::DeepSky)
        {
          ui->annotationsTableWidget->setItem(row,2,new QTableWidgetItem(a.getCoordinate().has_value()?QString::fromStdString(coordinates::hourAngleToString(a.getCoordinate().value().x,1)):""));
        }
        else
        {
          ui->annotationsTableWidget->setItem(row,2,new QTableWidgetItem(a.getCoordinate().has_value()?QString::fromStdString(coordinates::angleToString(a.getCoordinate().value().x,1)):""));
        }
        ui->annotationsTableWidget->setItem(row,3,new QTableWidgetItem(a.getCoordinate().has_value()?QString::fromStdString(coordinates::angleToString(a.getCoordinate().value().y,1)):""));
        ui->annotationsTableWidget->setItem(row,4,new QTableWidgetItem(a.getText()));
        ++row;
      }
      currentRow = -1;
      emit annotationSelected(-1,-1);
    }
  }
  else
  {
    ui->annotationsTableWidget->setRowCount(0);
  }
}

// void AnnotationsFrame::layerRenamed(const QString& text)
// {
//   annotations->getLayer(currentLayer).setName(text);
//   ui->layerBox->setItemText(currentLayer,text);
// }

void AnnotationsFrame::deleteSelected()
{
  if (currentLayer >= 0)
  {
    emit annotationSelected(-1,-1);
    std::vector<Annotation> list;
    int row = 0;
    for (const Annotation& a : annotations->getLayer(currentLayer).getAll())
    {
      if (!ui->annotationsTableWidget->selectionModel()->isRowSelected(row))
      {
        list.push_back(a);
      }
      ++row;
    }
    annotations->getLayer(currentLayer).setAll(list);
    emit annotationsChanged();
    update();
  }
}

void AnnotationsFrame::editSelected()
{
  if (currentLayer >= 0)
  {
    int index = ui->annotationsTableWidget->currentRow();
    if (index >= 0)
    {
      Annotation& a = annotations->getLayer(currentLayer).at(index);
      AnnotationEditorDialog* d = new AnnotationEditorDialog(&a,this);
      if (d->exec())
      {
        emit annotationsChanged();
        update();
      }
      d->deleteLater();
    }
  }
}

void AnnotationsFrame::moveSelectedTo(int index)
{
  if (currentLayer >= 0)
  {
    if (index < 0)
    {
      SelectLayerDialog* d = new SelectLayerDialog(annotations,this);
      if (!d->exec())
      {
        return;
      }
      index = d->getLayer();
      d->deleteLater();
    }
    emit annotationSelected(-1,-1);
    std::vector<Annotation> list;
    std::vector<Annotation> remaining;
    int row = 0;
    for (const Annotation& a : annotations->getLayer(currentLayer).getAll())
    {
      if (ui->annotationsTableWidget->selectionModel()->isRowSelected(row))
      {
        list.push_back(a);
      }
      else
      {
        remaining.push_back(a);
      }
      ++row;
    }
    annotations->getLayer(currentLayer).setAll(remaining);
    AnnotationLayer& layer = annotations->getLayer(index);
    for (const Annotation& a : list)
    {
      layer.add(a);
    }
    emit annotationsChanged();
    update();
  }
}

void AnnotationsFrame::copySelectedTo(int index)
{
  if (currentLayer >= 0)
  {
    if (index < 0)
    {
      SelectLayerDialog* d = new SelectLayerDialog(annotations,this);
      if (!d->exec())
      {
        return;
      }
      index = d->getLayer();
    }
    emit annotationSelected(-1,-1);
    std::vector<Annotation> list;
    int row = 0;
    for (const Annotation& a : annotations->getLayer(currentLayer).getAll())
    {
      if (ui->annotationsTableWidget->selectionModel()->isRowSelected(row))
      {
        list.push_back(a);
      }
      ++row;
    }
    AnnotationLayer& layer = annotations->getLayer(index);
    for (const Annotation& a : list)
    {
      layer.add(a);
    }
    emit annotationsChanged();
    update();
  }
}

void AnnotationsFrame::cellChanged(int row, int col)
{
  if (currentLayer >= 0)
  {
    QString s = ui->annotationsTableWidget->item(row,col)->text();
    Annotation& a = annotations->getLayer(currentLayer).at(row);
    switch (col)
    {
      case 0:
        {
          PixelCoordinate p = a.getPosition();
          p.x = s.toInt();
          a.setPosition(p);
        }
        break;
      case 1:
        {
          PixelCoordinate p = a.getPosition();
          p.y = s.toInt();
          a.setPosition(p);
        }
        break;
      case 2:
        if (s.isEmpty())
        {
          QString s1 = ui->annotationsTableWidget->item(row,col+1)->text();
          if (s1.isEmpty())
          {
            a.setCoordinate(std::optional<WorldCoordinate>());
          }
        }
        else
        {
          WorldCoordinate w = a.getCoordinate().value_or(WorldCoordinate());
          if (projectType == Project::Type::DeepSky)
          {
            w.x = coordinates::hourAngleFromString(s.toStdString());
          }
          else
          {
            w.x = coordinates::angleFromString(s.toStdString());
          }
          a.setCoordinate(w);
        }
        break;
      case 3:
        if (s.isEmpty())
        {
          QString s1 = ui->annotationsTableWidget->item(row,col-1)->text();
          if (s1.isEmpty())
          {
            a.setCoordinate(std::optional<WorldCoordinate>());
          }
        }
        else
        {
          WorldCoordinate w = a.getCoordinate().value_or(WorldCoordinate());
          w.y = coordinates::angleFromString(s.toStdString());
          a.setCoordinate(w);
        }
        break;
      case 4:
        a.setText(s);
        break;
    }
    emit annotationsChanged();
  }
}

void AnnotationsFrame::cellClicked(int row, int /*col*/)
{
  if (currentLayer >= 0)
  {
    currentRow = row;
    emit annotationSelected(currentLayer,row);
  }
}

