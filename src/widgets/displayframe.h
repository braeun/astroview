#ifndef DISPLAYFRAME_H
#define DISPLAYFRAME_H

#include "../structs.h"
#include <QFrame>

namespace Ui {
class DisplayFrame;
}

class Project;
class ImageWidget;

class DisplayFrame : public QFrame
{
  Q_OBJECT

public:
  explicit DisplayFrame(QWidget *parent = nullptr);
  ~DisplayFrame();

  void setWidget(ImageWidget* w);

  void setBrightness(int b);

  void setScale(int s);

  void setOverlayType(Overlay::Type t);

  void setOverlayDelta(double dx, double dy);

  void setOverlayAngle(double a);

  QRect getAOI() const;

  //  void setSelection(const QRect& r);

  void clearAOI();

  void displayProject(const Project* prj);

  // QImage getImage() const;

signals:
  void aoiSelected(int x, int y, int w, int h);

  void requestContextMenu(QPoint ipos, QPoint mpos);

private:
//  void pointSelected(int x, int y);
  void cursorMoved(int x, int y);
//  void setImage(const QImage& img);
  void updateImageWidget();

  Ui::DisplayFrame *ui;
  int brightness;
  int scale;
  Overlay overlay;
  const Project* project;
  QPoint selectedPoint;
};

#endif // DISPLAYFRAME_H
