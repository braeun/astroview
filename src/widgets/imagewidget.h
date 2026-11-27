#ifndef IMAGEWIDGET_H
#define IMAGEWIDGET_H

#include "../structs.h"
#include <QWidget>
#include <QImage>

class Project;
class QPainter;

class ImageWidget : public QWidget
{
  Q_OBJECT
public:
  explicit ImageWidget(QWidget *parent = nullptr);

  virtual int heightForWidth(int w) const override;

  void setProject(const Project* prj);

  /**
   * @brief Set the image brightness.
   *
   * The image is scaled by the brightness factor. This factor is based
   * on a scale of 10. This means a brightness of 10 keeps the original
   * image. A brightness of 20 doubles the brightness of the image.
   * @param b the brightness scaled by 10
   */
  void setBrightness(int b);

  void adjustSize();

  void setScale(int s);

  void setScaleUp(bool flag);

  void clearAOI();

  QRect getAOI() const;

  void setOverlay(const Overlay& o);

  void setOverlayAnnotations(bool flag);

  void setOverlayGrid(bool flag);

  void setOverlayGridSpacing(double a);

  QImage renderToImage();

//  void setSelection(const QRect& r);

signals:
  void cursorMoved(int x, int y);

  void aoiSelected(int x, int y, int w, int h);

//  void pointSelected(int x, int y);

  void requestContextMenu(QPoint ipos, QPoint mpos);

protected:
  virtual void paintEvent(QPaintEvent* event) override;
  void mousePressEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;

private:
  void drawAOI(QPainter& p);
  void drawCrossHair(QPainter& p);
  void drawGrid(QPainter& p);
  void drawAnnotations(QPainter& p, int layer);
  void drawBodyGrid(QPainter& p);

  const Project* project;
  QImage image;
  int brightness;
  bool fit;
  bool scaleUp;
  double scale;
  QPoint dragStart;
  QPoint dragStop;
  QRect aoi;
  Overlay overlay;
  bool overlayAnnotations;
  bool overlayGrid;
  double gridSpacing;
};

#endif // IMAGEWIDGET_H
