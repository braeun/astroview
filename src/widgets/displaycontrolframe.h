#ifndef DISPLAYCONTROLFRAME_H
#define DISPLAYCONTROLFRAME_H

#include "../structs.h"
#include <QFrame>

namespace Ui {
class DisplayControlFrame;
}

class DisplayControlFrame : public QFrame
{
  Q_OBJECT

public:
  explicit DisplayControlFrame(QWidget *parent = nullptr);
  ~DisplayControlFrame();

  int getScale() const;

signals:
  void scale(int s);
  void brighten(int s);
  void rotate(double a);
  void flipX(bool flag);
  void flipY(bool flag);
  void overlayType(Overlay::Type type);
  void overlayDelta(int d, Overlay::Unit unit);
  void overlayAngle(double a);

private:
  Ui::DisplayControlFrame *ui;
  Overlay overlay;
};

#endif // DISPLAYCONTROLFRAME_H
