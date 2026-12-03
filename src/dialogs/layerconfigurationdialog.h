#ifndef LAYERCONFIGURATIONDIALOG_H
#define LAYERCONFIGURATIONDIALOG_H

#include <QDialog>
#include <QFont>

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

  QFont getFont() const;

private:
  void selectFont();

  Ui::LayerConfigurationDialog *ui;
  QFont font;
};

#endif // LAYERCONFIGURATIONDIALOG_H
