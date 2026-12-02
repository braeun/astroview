#ifndef LAYERCONFIGURATIONDIALOG_H
#define LAYERCONFIGURATIONDIALOG_H

#include <QDialog>

namespace Ui { class LayerConfigurationDialog; }

class AnnotationLayer;

class LayerConfigurationDialog : public QDialog
{
  Q_OBJECT

public:
  explicit LayerConfigurationDialog(const AnnotationLayer& layer, QWidget *parent = nullptr);
  ~LayerConfigurationDialog();

  QString getName() const;

  QColor getColor() const;

private:
  Ui::LayerConfigurationDialog *ui;
};

#endif // LAYERCONFIGURATIONDIALOG_H
