#ifndef FITPLATECONSTANTSDIALOG_H
#define FITPLATECONSTANTSDIALOG_H

#include <QDialog>

namespace Ui {
class FitPlateConstantsDialog;
}

class FitPlateConstantsDialog : public QDialog
{
  Q_OBJECT
public:
  explicit FitPlateConstantsDialog(const QStringList& layers, QWidget *parent = nullptr);
  ~FitPlateConstantsDialog();

  int getLayer() const;

  /**
   * @brief getPixelSize
   * @return specified pixel size in meter
   */
  double getPixelSize() const;

private:
  Ui::FitPlateConstantsDialog *ui;
};

#endif // FITPLATECONSTANTSDIALOG_H
