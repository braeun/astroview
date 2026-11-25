#ifndef CONFIGURATIONDIALOG_H
#define CONFIGURATIONDIALOG_H

#include <QDialog>
#include <QSettings>

namespace Ui {
class ConfigurationDialog;
}

class ConnectionConfigurationWidget;

class ConfigurationDialog : public QDialog
{
  Q_OBJECT

public:
  explicit ConfigurationDialog(QWidget *parent = nullptr);
  ~ConfigurationDialog();

  void commit();

private:
  void commitFields(QSettings& settings);
  void updateFields(const QSettings& settings);
  void saveSettings();
  void loadSettings();

  Ui::ConfigurationDialog *ui;
  ConnectionConfigurationWidget* connectionWidget;
};

#endif // CONFIGURATIONDIALOG_H
