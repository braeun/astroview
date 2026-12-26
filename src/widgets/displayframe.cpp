#include "displayframe.h"
#include "ui_displayframe.h"
#include "imagewidget.h"
#include "../coordinates.h"
#include "../project.h"
#include <QImageReader>
#include <QMessageBox>
#include <QApplication>
#include <QDebug>

DisplayFrame::DisplayFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::DisplayFrame),
  brightness(10),
  scale(0)
{
  ui->setupUi(this);
}

DisplayFrame::~DisplayFrame()
{
  delete ui;
}

void DisplayFrame::setWidget(ImageWidget* w)
{
  ui->imageArea->setWidget(w);
  connect(w,&ImageWidget::cursorMoved,this,&DisplayFrame::cursorMoved);
  connect(w,&ImageWidget::aoiSelected,this,&DisplayFrame::aoiSelected);
  connect(w,&ImageWidget::requestContextMenu,this,&DisplayFrame::requestContextMenu);
  setScale(scale);
}

void DisplayFrame::setBrightness(int b)
{
  brightness = b;
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setBrightness(brightness);
//  updateImageWidget();
}

void DisplayFrame::setScale(int s)
{
  scale = s;
  if (scale == 0)
  {
    ui->imageArea->setWidgetResizable(true);
  }
  else
  {
    ui->imageArea->setWidgetResizable(false);
    dynamic_cast<ImageWidget*>(ui->imageArea->widget())->adjustSize();
  }
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setScale(s);
  updateImageWidget();
}

void DisplayFrame::setOverlayType(Overlay::Type t)
{
  overlay.type = t;
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setOverlay(overlay);
}

void DisplayFrame::setOverlayDelta(double dx, double dy)
{
  overlay.dx = dx;
  overlay.dy = dy;
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setOverlay(overlay);
}

void DisplayFrame::setOverlayAngle(double a)
{
  overlay.angle = a;
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setOverlay(overlay);
}

QRect DisplayFrame::getAOI() const
{
  QRect r = dynamic_cast<ImageWidget*>(ui->imageArea->widget())->getAOI();
  return r;
}

//void ImageView::setSelection(const QRect &r)
//{
//  dynamic_cast<ImageWidget*>(widget())->setSelection(r);
//}

void DisplayFrame::clearAOI()
{
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->clearAOI();
}

void DisplayFrame::displayProject(const Project* prj)
{
  project = prj;
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setProject(project);
  if (!ui->imageArea->widgetResizable()) dynamic_cast<ImageWidget*>(ui->imageArea->widget())->adjustSize();
  // image = img;
  // updateImageWidget();
}

// QImage DisplayFrame::getImage() const
// {
//   return image;
// }



// void DisplayFrame::pointSelected(int x, int y)
// {
//   selectedPoint = QPoint(x,y);
//   overlay.x = x;
//   overlay.y = y;
//   dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setOverlay(overlay);
// }

void DisplayFrame::cursorMoved(int x, int y)
{
  QString txt = QString::asprintf("%4d,%4d",x,y);
  if (project && !project->getImage().isNull())
  {
    QColor c = project->getImage().pixelColor(x,y);
    if (c.isValid())
    {
      txt += ": " + QString::number(c.value());
    }
  }
  ui->cursorLabel->setText(txt);
  if (project && project->getCalibration())
  {
    auto lb = project->getCalibration()->fromXY(x,y);
    QString txt;
    if (project->getType() == Project::Type::DeepSky)
      txt = "RA: " + QString::fromStdString(coordinates::hourAngleToString(lb.x)) + " De: " + QString::fromStdString(coordinates::angleToString(lb.y));
    else
      txt = "Lo: " + QString::fromStdString(coordinates::angleToString(lb.x)) + " La: " + QString::fromStdString(coordinates::angleToString(lb.y));
    ui->coordinatesLabel->setText(txt);
  }
  else
  {
    ui->coordinatesLabel->setText("Not Available");
  }
}

void DisplayFrame::updateImageWidget()
{
  dynamic_cast<ImageWidget*>(ui->imageArea->widget())->setBrightness(brightness);
  if (!ui->imageArea->widgetResizable()) dynamic_cast<ImageWidget*>(ui->imageArea->widget())->adjustSize();
}

