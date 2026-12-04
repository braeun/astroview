#include "imagewidget.h"
#include "../project.h"
#include "../settings.h"
#include <QPixmap>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QPainter>
#include <QDebug>
#include <QSettings>
#include <algorithm>
#include <cmath>
#include <iostream>

ImageWidget::ImageWidget(QWidget *parent): QWidget(parent),
  project(nullptr),
  brightness(10),
  fit(false),
  scaleUp(false),
  scale(1),
  overlayAnnotations(true),
  overlayGrid(true),
  gridSpacing(5.0*M_PI/180.0)
{
  setMouseTracking(true);
//  setCursor(Qt::CrossCursor);
}

int ImageWidget::heightForWidth(int w) const
{
  if (image.isNull()) return -1;
  return static_cast<int>(static_cast<double>(image.height())/image.width()*w);
}

void ImageWidget::setProject(const Project* prj)
{
  project = prj;
  setBrightness(brightness);
  update();
}


void ImageWidget::setBrightness(int b)
{
  brightness = b;
  if (project)
  {
    image = project->getImage();
    // if (b / 10 == 1)
    // {
    //   update();
    //   return;
    // }
    if (image.format() == QImage::Format_Grayscale8)
    {
      uchar* ptr = image.bits();
      for (int i=0;i<image.width()*image.height();i++)
      {
        uint32_t v = *ptr * brightness / 10;
        if (v > 0xFF) v = 0xFF;
        *ptr = (v & 0xFF);
        ptr++;
      }
    }
    else if (image.format() == QImage::Format_Grayscale16)
    {
      uint16_t* ptr = reinterpret_cast<uint16_t*>(image.bits());
      for (int i=0;i<image.width()*image.height();i++)
      {
        uint32_t v = *ptr * brightness / 10;
        if (v > 0xFFFF) v = 0xFFFF;
        *ptr = (v & 0xFF);
        ptr++;
      }
    }
    else
    {
      uint32_t* ptr = reinterpret_cast<uint32_t*>(image.bits());
      for (int i=0;i<image.width()*image.height();i++)
      {
        uint32_t r = ((*ptr >> 16) & 0xFF) * brightness / 10;
        if (r > 0xFF) r = 0xFF;
        uint32_t g = ((*ptr >> 8) & 0xFF) * brightness / 10;
        if (g > 0xFF) g = 0xFF;
        uint32_t b = (*ptr & 0xFF) * brightness / 10;
        if (b > 0xFF) b = 0xFF;
        *ptr = 0xFF000000 + (r << 16)  + (g << 8)  + b;
        ptr++;
      }
    }
    update();
  }
}

void ImageWidget::adjustSize()
{
  if (!image.isNull() && !fit)
  {
    resize(image.width()*scale,image.height()*scale);
  }
}

void ImageWidget::setScale(int s)
{
  fit = (s == 0);
  scale = s;
}

void ImageWidget::setScaleUp(bool flag)
{
  scaleUp = flag;
}

void ImageWidget::clearAOI()
{
  dragStart = QPoint();
  dragStop = QPoint();
  aoi = QRect();
  update();
}

QRect ImageWidget::getAOI() const
{
  if (aoi.isEmpty())
  {
    if (!image.isNull())
    {
      return QRect(QPoint(0,0),image.size());
    }
  }
  return aoi;
}

void ImageWidget::setOverlay(const Overlay& o)
{
  overlay = o;
  update();
}

void ImageWidget::setOverlayAnnotations(bool flag)
{
  overlayAnnotations = flag;
  update();
}

void ImageWidget::setOverlayGrid(bool flag)
{
  overlayGrid = flag;
  update();
}

void ImageWidget::setOverlayGridSpacing(double a)
{
  gridSpacing = a;
  update();
}


QImage ImageWidget::renderToImage()
{
  double oldScale = scale;
  scale = 1;
  QImage img = project->getImage();
  QPainter p(&img);
  for (size_t layer=0;layer<project->getAnnotations().getLayerCount();++layer)
  {
    drawAnnotations(p,layer);
  }
  scale = oldScale;
  return img;
}

//void ImageWidget::setSelection(const QRect &r)
//{
//  if (r.isNull())
//  {
//    clearSelection();
//  }
//  else
//  {
//    selectionStart = r.topLeft();
//    selectionEnd = r.bottomRight();
//  }
//  update();
//}




void ImageWidget::paintEvent(QPaintEvent* /*event*/)
{
  QPainter p(this);
  p.fillRect(p.window(),Qt::darkRed);
  if (!image.isNull())
  {
    if (fit)
    {
      scale = std::min(static_cast<double>(width()) / image.width(),static_cast<double>(height()) / image.height());
      if (scale > 1 && !scaleUp) scale = 1.0;
    }
    int w = static_cast<int>(image.width() * scale);
    int h = static_cast<int>(image.height() * scale);
//    QRect r((width()-w)/2,(height()-h)/2,w,h);
    QRect r(0,0,w,h);
    p.drawImage(r,image.scaled(w,h,Qt::IgnoreAspectRatio,Qt::SmoothTransformation));
    p.setClipRect(r);
#if 0
    p.save();
//    p.translate(-overlay.x*scale,-overlay.y*scale);
    p.translate(overlay.x*scale,overlay.y*scale);
    p.rotate(-overlay.angle);
    p.translate(-overlay.x*scale,-overlay.y*scale);
    switch (overlay.type)
    {
      case Overlay::Crosshair:
        drawCrossHair(p);
        break;
      case Overlay::Rectangular:
        drawGrid(p);
        break;
      case Overlay::None:
        break;
    }
    p.restore();
#endif
    if (overlayGrid && project->getBodyCoordinates())
    {
      p.save();
      drawBodyGrid(p);
      p.restore();
    }
    if (overlayAnnotations)
    {
      for (size_t layer=0;layer<project->getAnnotations().getLayerCount();++layer)
      {
        p.save();
        drawAnnotations(p,layer);
        p.restore();
      }
    }
    drawAOI(p);
  }
}

void ImageWidget::drawAOI(QPainter &p)
{
  if (aoi.isEmpty()) return;
  QPoint tl = aoi.topLeft() * scale;
  QPoint br = aoi.bottomRight() * scale;
  p.save();
  p.setPen(Qt::yellow);
  p.drawRect(QRect(tl,br));
  p.restore();
}

void ImageWidget::drawCrossHair(QPainter& p)
{
  p.setPen(Qt::red);
  int x = static_cast<int>(round(overlay.x*scale));
  int y = static_cast<int>(round(overlay.y*scale));
  p.drawLine(-image.width()*scale/2,y,3*image.width()*scale/2,y);
  p.drawLine(x,-image.height()*scale/2,x,3*image.height()*scale/2);
}

void ImageWidget::drawGrid(QPainter& p)
{
  p.setPen(Qt::red);
  double x = overlay.x * scale;
  int y0 = -image.height() * scale / 2;
  int y1 = 3 * image.height() * scale / 2;
  while (round(x) >= -image.width()*scale/2)
  {
    p.drawLine(x,y0,x,y1);
    x -= overlay.dx * scale;
  }
  x = (overlay.x + overlay.dx) * scale;
  while (round(x) <= 3*image.width()*scale/2)
  {
    p.drawLine(x,y0,x,y1);
    x += overlay.dx * scale;
  }
  double y = overlay.y * scale;
  int x0 = -image.width() * scale / 2;
  int x1 = 3 * image.width() * scale / 2;
  while (round(y) >= -image.height()*scale/2)
  {
    p.drawLine(x0,y,x1,y);
    y -= overlay.dy * scale;
  }
  y = (overlay.y + overlay.dy) * scale;
  while (round(y) <= 3*image.height()*scale/2)
  {
    p.drawLine(x0,y,x1,y);
    y += overlay.dy * scale;
  }
}

void ImageWidget::drawAnnotations(QPainter& p, int layer)
{
  const AnnotationLayer& l = project->getAnnotations().getLayer(layer);
  if (!l.isActive()) return;
  QFontMetrics fm = p.fontMetrics();
  auto clip = p.clipBoundingRect();
  int dx = QSettings().value(settings::display_text_offset_x,settings::display_text_offset_value_x).toInt();
  int dy = QSettings().value(settings::display_text_offset_y,settings::display_text_offset_value_y).toInt();
  p.setPen(l.getColor());
  p.setFont(l.getFont());
  for (const Annotation& a : l.getAll())
  {
    QString txt = a.getText();
    QPoint pt = a.getPoint() * scale;
    p.setBrush(Qt::yellow);
    p.drawEllipse(pt,1,1);
    pt += QPoint(a.getXOffsetText().value_or(dx),a.getYOffsetText().value_or(-dy));
    if (pt.x()+fm.horizontalAdvance(txt) > clip.right())
    {
      pt.setX(clip.right()-fm.horizontalAdvance(txt));
    }
    if (pt.y()-fm.ascent() < clip.top())
    {
      pt.setY(fm.ascent());
    }
    p.drawText(pt,txt);
  }
}

void ImageWidget::drawBodyGrid(QPainter& p)
{
  p.setPen(Qt::green);
  auto bc = project->getBodyCoordinates();
  double delta = gridSpacing;
  for (double b=M_PI/2-delta;b>=-M_PI/2+delta;b-=delta)
  {
    double l = -M_PI;
    auto last = bc->toXY(l,b);
    bool lastvisible = bc->isVisible(l,b);
    l += delta / 10;
    while (l <= M_PI)
    {
      auto xy = bc->toXY(l,b);
      auto visible = bc->isVisible(l,b);
      if (visible && lastvisible)
      {
        p.drawLine(last.x*scale,last.y*scale,xy.x*scale,xy.y*scale);
      }
      last = xy;
      lastvisible = visible;
      l += delta / 10;
    }
  }
  for (double l=-M_PI;l<=M_PI;l+=delta)
  {
    double b = M_PI / 2;
    auto last = bc->toXY(l,b);
    bool lastvisible = bc->isVisible(l,b);
    b -= delta / 10;
    while (b >= -M_PI/2)
    {
      auto xy = bc->toXY(l,b);
      auto visible = bc->isVisible(l,b);
      if (visible && lastvisible)
      {
        p.drawLine(last.x*scale,last.y*scale,xy.x*scale,xy.y*scale);
      }
      last = xy;
      lastvisible = visible;
      b -= delta / 10;
    }
  }
}

void ImageWidget::mousePressEvent(QMouseEvent *event)
{
  if (image.isNull()) return;
  QPoint p = event->pos() / scale;
  if (p.x() < 0 || p.x() >= image.width() || p.y() < 0 || p.y() >= image.height()) return;
  if (event->button() == Qt::MouseButton::LeftButton)
  {
    dragStart = event->pos();
    dragStop = event->pos();
    aoi = QRect();
    update();
  }
  else if (event->button() == Qt::MouseButton::RightButton)
  {
    emit requestContextMenu(p,mapToGlobal(event->pos()));
//    emit pointSelected(p.x(),p.y());
    update();
  }
}

void ImageWidget::mouseReleaseEvent(QMouseEvent *event)
{
  if (image.isNull()) return;
  if (event->button() == Qt::MouseButton::LeftButton)
  {
    if (dragStart == dragStop)
    {
      dragStart = QPoint();
      dragStop = QPoint();
      aoi = QRect();
    }
    repaint();
//    QPoint p = event->pos();
//    if (p.x() < 0 || p.x() >= image.width() || p.y() < 0 || p.y() >= image.height()) return;
    QRect r = getAOI();
    /*if (!r.isEmpty())*/
    emit aoiSelected(r.x(),r.y(),r.width(),r.height());
    update();
  }
}

void ImageWidget::mouseMoveEvent(QMouseEvent *event)
{
  if (image.isNull()) return;
  QPoint p = event->pos() / scale;
//  qDebug() << scale << p.x() << p.y() << image.width() << image.height();
  if (p.x() < 0 || p.x() >= image.width() || p.y() < 0 || p.y() >= image.height()) return;
  if (event->buttons() == Qt::LeftButton)
  {
//    double scale = static_cast<double>(image.width()) / static_cast<double>(imageRect.width());
    if (event->buttons().testFlag(Qt::MouseButton::LeftButton))
    {
      dragStop = event->pos();
      QPoint tl = (dragStart) / scale;
      QPoint br = (dragStop) / scale;
      aoi = QRect(tl,br).normalized();
      repaint();
//      emit aoiChanged(aoi);
    }
    update();
  }
  emit cursorMoved(p.x(),p.y());
}



