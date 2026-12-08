#ifndef FITBODYCOORDINATESDIALOG_H
#define FITBODYCOORDINATESDIALOG_H

#include <QDialog>

namespace Ui { class FitBodyCoordinatesDialog; }

class FitBodyCoordinatesDialog : public QDialog
{
  Q_OBJECT

public:
  explicit FitBodyCoordinatesDialog(const QStringList& layers, QWidget *parent = nullptr);
  ~FitBodyCoordinatesDialog();

  int getLayer() const;

  double getRadius() const;

  double getL0() const;

  double getB0() const;

private:
  Ui::FitBodyCoordinatesDialog *ui;
};

#endif // FITBODYCOORDINATESDIALOG_H
