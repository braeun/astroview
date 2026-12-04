#ifndef SELECTLAYERDIALOG_H
#define SELECTLAYERDIALOG_H

#include <QDialog>

namespace Ui { class SelectLayerDialog; }

class Annotations;

class SelectLayerDialog : public QDialog
{
  Q_OBJECT

public:
  explicit SelectLayerDialog(const Annotations* annotations, QWidget *parent = nullptr);
  ~SelectLayerDialog();

  int getLayer() const;

private:
  Ui::SelectLayerDialog *ui;
};

#endif // SELECTLAYERDIALOG_H
