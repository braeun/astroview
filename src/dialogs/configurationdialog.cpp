#include "configurationdialog.h"
#include "ui_configurationdialog.h"
#include "../palettefactory.h"
#include "../settings.h"
#ifdef HAVE_ASTRODB
#include <astrodb/settings.h>
#include <astrodb-guiqt/connectionconfigurationwidget.h>
#endif
#include <spdlog/common.h>
#include <QFileDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QStyleFactory>

ConfigurationDialog::ConfigurationDialog( QWidget *parent):QDialog(parent),
  ui(new Ui::ConfigurationDialog)
{
  ui->setupUi(this);
#ifdef HAVE_ASTRODB
  connectionWidget = new ConnectionConfigurationWidget(this);
  ui->connectionLayout->addWidget(connectionWidget,1);
#else
  ui->tabWidget->removeTab(ui->tabWidget->indexOf(ui->databaseTab));
//  ui->databaseTab->setVisible(false);
#endif
  ui->styleBox->insertItems(0,QStyleFactory::keys());
  for (const QString& key : PaletteFactory::getPaletteNames())
  {
    ui->paletteBox->addItem(key);
  }
  std::vector<spdlog::string_view_t> levels SPDLOG_LEVEL_NAMES;
  for (const auto& level : levels)
  {
    ui->appLevelBox->addItem(QString(level.data()));
    ui->analyseLevelBox->addItem(QString(level.data()));
    ui->displayLevelBox->addItem(QString(level.data()));
    ui->fileLevelBox->addItem(QString(level.data()));
  }
  auto savebtn = ui->buttonBox->addButton("Save...",QDialogButtonBox::ActionRole);
  connect(savebtn,&QAbstractButton::pressed,this,&ConfigurationDialog::saveSettings);
  auto loadbtn = ui->buttonBox->addButton("Load...",QDialogButtonBox::ActionRole);
  connect(loadbtn,&QAbstractButton::pressed,this,&ConfigurationDialog::loadSettings);
  QSettings settings;
  updateFields(settings);
}

ConfigurationDialog::~ConfigurationDialog()
{
  delete ui;
}

void ConfigurationDialog::commit()
{
  QSettings settings;
  commitFields(settings);
  QString style = settings.value(settings::style,settings::style_value).toString();
  QApplication::setStyle(QStyleFactory::create(style));
  QString palette = settings.value(settings::style_palette,settings::style_palette_value).toString();
  QApplication::setPalette(PaletteFactory::getPalette(palette));
}

void ConfigurationDialog::commitFields(QSettings &settings)
{
  settings.setValue(settings::style,ui->styleBox->currentText());
  settings.setValue(settings::style_palette,ui->paletteBox->currentText());
  settings.setValue(settings::startup_splashscreen,ui->splashScreenBox->isChecked());
  settings.setValue(settings::startup_splashtime,ui->splashScreenTimeBox->value());
  settings.setValue(settings::startup_maximized,ui->startMaximizedBox->isChecked());
  settings.setValue(settings::startup_open_last,ui->openLastBox->isChecked());

#ifdef HAVE_ASTRODB
  settings.setValue(astrodb::settings::database_driver,connectionWidget->getDriver());
  settings.setValue(astrodb::settings::database_name,connectionWidget->getDatabase());
  settings.setValue(astrodb::settings::database_user,connectionWidget->getUser());
  settings.setValue(astrodb::settings::database_passwd,connectionWidget->getPassword());
#endif

  settings.setValue(settings::bib_global,ui->globalBibButton->isChecked());
  settings.setValue(settings::bib_global_file,ui->globalBibField->text());
  settings.setValue(settings::bib_format_insert,ui->insertFormatField->text());
  settings.setValue(settings::bib_autocopy_insert,ui->autoCopyBox->isChecked());

  settings.setValue(settings::log_level_app,static_cast<int>(spdlog::level::from_str(ui->appLevelBox->currentText().toStdString())));
  settings.setValue(settings::log_level_analyse,static_cast<int>(spdlog::level::from_str(ui->analyseLevelBox->currentText().toStdString())));
  settings.setValue(settings::log_level_widget,static_cast<int>(spdlog::level::from_str(ui->displayLevelBox->currentText().toStdString())));
  settings.setValue(settings::log_level_file,static_cast<int>(spdlog::level::from_str(ui->fileLevelBox->currentText().toStdString())));
  settings.setValue(settings::log_filename,ui->logFilenameField->text());
  settings.setValue(settings::log_maxfilesize,ui->maxFileSizeBox->value()*1000);
  settings.setValue(settings::log_maxfiles,ui->maxFileCountBox->value());
  settings.setValue(settings::log_rot_hour,ui->hourBox->value());
  settings.setValue(settings::log_rot_minute,ui->minuteBox->value());
  if (ui->singleFileButton->isChecked())
    settings.setValue(settings::log_filetype,0);
  else if (ui->rotFileButton->isChecked())
    settings.setValue(settings::log_filetype,1);
  else if (ui->dailyFileButton->isChecked())
    settings.setValue(settings::log_filetype,2);
}



void ConfigurationDialog::updateFields(const QSettings &settings)
{
  ui->styleBox->setCurrentText(settings.value(settings::style,settings::style_value).toString());
  ui->paletteBox->setCurrentText(settings.value(settings::style_palette,settings::style_palette_value).toString());
  ui->splashScreenBox->setChecked(settings.value(settings::startup_splashscreen,settings::startup_splashscreen_value).toBool());
  ui->splashScreenTimeBox->setValue(settings.value(settings::startup_splashtime,settings::startup_splashtime_value).toInt());
  ui->startMaximizedBox->setChecked(settings.value(settings::startup_maximized,settings::startup_maximized_value).toBool());
  ui->openLastBox->setChecked(settings.value(settings::startup_open_last,settings::startup_open_last_value).toBool());

#ifdef HAVE_ASTRODB
  connectionWidget->setDriver(settings.value(astrodb::settings::database_driver,astrodb::settings::database_driver_value).toString());
  connectionWidget->setDatabase(settings.value(astrodb::settings::database_name,astrodb::settings::database_name_value).toString());
  connectionWidget->setUser(settings.value(astrodb::settings::database_user,astrodb::settings::database_user_value).toString());
  connectionWidget->setPassword(settings.value(astrodb::settings::database_passwd,astrodb::settings::database_passwd_value).toString());
#endif

  ui->globalBibButton->setChecked(settings.value(settings::bib_global,settings::bib_global_value).toBool());
  ui->internalBibButton->setChecked(!settings.value(settings::bib_global,settings::bib_global_value).toBool());
  ui->globalBibField->setText(settings.value(settings::bib_global_file,"").toString());
  ui->insertFormatField->setText(settings.value(settings::bib_format_insert,settings::bib_format_insert_value).toString());
  ui->autoCopyBox->setChecked(settings.value(settings::bib_autocopy_insert,settings::bib_autocopy_insert_value).toBool());

  std::string txt = spdlog::level::to_string_view(static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_app,settings::log_level_app_value).toInt())).data();
  ui->appLevelBox->setCurrentText(QString::fromStdString(txt));
  txt = spdlog::level::to_string_view(static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_analyse,settings::log_level_analyse_value).toInt())).data();
  ui->analyseLevelBox->setCurrentText(QString::fromStdString(txt));
  txt = spdlog::level::to_string_view(static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_widget,settings::log_level_widget_value).toInt())).data();
  ui->displayLevelBox->setCurrentText(QString::fromStdString(txt));
  txt = spdlog::level::to_string_view(static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_file,settings::log_level_file_value).toInt())).data();
  ui->fileLevelBox->setCurrentText(QString::fromStdString(txt));
  ui->logFilenameField->setText(settings.value(settings::log_filename,settings::log_filename_value).toString());
  ui->maxFileSizeBox->setValue(settings.value(settings::log_maxfilesize,settings::log_maxfilesize_value).toInt());
  ui->maxFileCountBox->setValue(settings.value(settings::log_maxfiles,settings::log_maxfiles_value).toInt());
  ui->maxFileSizeBox->setValue(settings.value(settings::log_maxfilesize,settings::log_maxfilesize_value).toInt()/1000);
  ui->hourBox->setValue(settings.value(settings::log_rot_hour,settings::log_rot_hour_value).toInt());
  ui->minuteBox->setValue(settings.value(settings::log_rot_minute,settings::log_rot_minute_value).toInt());
  ui->singleFileButton->setChecked(settings.value(settings::log_filetype,settings::log_filetype_value).toInt()==0);
  ui->rotFileButton->setChecked(settings.value(settings::log_filetype,settings::log_filetype_value).toInt()==1);
  ui->dailyFileButton->setChecked(settings.value(settings::log_filetype,settings::log_filetype_value).toInt()==2);
}

void ConfigurationDialog::saveSettings()
{
  QSettings settings;
  QString path = settings.value(settings::setting_path,".").toString();
  QString fn = QFileDialog::getSaveFileName(this,QApplication::applicationDisplayName(),path,"Settings File (*.ini)");
  if (!fn.isNull())
  {
    QSettings out(fn,QSettings::Format::NativeFormat);
    if (!out.isWritable())
    {
      QMessageBox::warning(this,QApplication::applicationDisplayName(),"Failed to open settings file for writing!");
    }
    else
    {
      out.clear();
      commitFields(out);
    }
  }
}

void ConfigurationDialog::loadSettings()
{
  QSettings settings;
  QString path = settings.value(settings::setting_path,".").toString();
  QString fn = QFileDialog::getOpenFileName(this,QApplication::applicationDisplayName(),path,"Settings File (*.ini)");
  if (!fn.isNull())
  {
    QSettings in(fn,QSettings::Format::NativeFormat);
    updateFields(in);
  }
}
