/********************************************************************************
 *                                                                              *
 * AstroView - application startup                                              *
 *                                                                              *
 * modified: 2026-12-26                                                         *
 *                                                                              *
 ********************************************************************************
 * Copyright (C) Harald Braeuning                                               *
 ********************************************************************************
 * This file is part of AstroView.                                              *
 * AstroView is free software: you can redistribute it and/or modify it         *
 * under the terms of the GNU General Public License as published by the Free   *
 * Software Foundation, either version 3 of the License, or (at your option)    *
 * any later version.                                                           *
 * AstroView is distributed in the hope that it will be useful, but             *
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for  *
 * more details.                                                                *
 * You should have received a copy of the GNU General Public License along with *
 * AstroView. If not, see <https://www.gnu.org/licenses/>.                      *
 ********************************************************************************/

#include "mainwindow.h"
#include "palettefactory.h"
#include "settings.h"
#ifdef HAVE_ASTRODB
#include <astrodb/database.h>
#include <astrodb/settings.h>
#endif
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/dist_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/qt_sinks.h>
#include <QApplication>
#include <QDateTime>
#include <QMessageBox>
#include <QPainter>
#include <QSettings>
#include <QSplashScreen>
#include <QStyleFactory>
#include <QTimer>

const char* appLogger = "app";
const char* analyseLogger = "analyse";
const char* displaySink = "display";

static std::shared_ptr<spdlog::sinks::dist_sink_mt> dist_sink;
static MainWindow* mainwindow = nullptr;
static QSplashScreen* splash = nullptr;

void configureLoggers()
{
  QSettings settings;
  spdlog::level::level_enum level;
  level = static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_app,settings::log_level_app_value).toInt());
  spdlog::get(appLogger)->set_level(level);
  level = static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_analyse,settings::log_level_analyse_value).toInt());
  spdlog::get(analyseLogger)->set_level(level);
  std::vector<std::shared_ptr<spdlog::sinks::sink>> sinks;
  int maxlines = settings.value(settings::log_maxlines,settings::log_maxlines_value).toInt();
  auto qt_sink = std::make_shared<spdlog::sinks::qt_color_sink_mt>(mainwindow->getBrowser(),maxlines);
  level = static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_widget,settings::log_level_widget_value).toInt());
  qt_sink->set_level(level);
  sinks.push_back(qt_sink);
  level = static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_file,settings::log_level_file_value).toInt());
  if (level != spdlog::level::level_enum::off)
  {
    int filetype = settings.value(settings::log_filetype,settings::log_filetype_value).toInt();
    std::string filename = settings.value(settings::log_filename,settings::log_filename_value).toString().toStdString();
    std::shared_ptr<spdlog::sinks::sink> sink;
    if (filetype == 0)
    {
      sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename);
    }
    else if (filetype == 1)
    {
      std::size_t maxsize = settings.value(settings::log_maxfilesize,settings::log_maxfilesize_value).toLongLong();
      std::size_t maxcnt = settings.value(settings::log_maxfiles,settings::log_maxfiles_value).toLongLong();
      sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(filename,maxsize,maxcnt);
    }
    else if (filetype == 2)
    {
      std::size_t h = settings.value(settings::log_rot_hour,settings::log_rot_hour_value).toInt();
      std::size_t m = settings.value(settings::log_rot_minute,settings::log_rot_minute_value).toInt();
      sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(filename,h,m);
    }
    if (sink)
    {
      sink->set_level(level);
      sinks.push_back(sink);
    }
  }
  dist_sink->set_sinks(sinks);
}

void setupLoggers()
{
  QSettings settings;
  spdlog::level::level_enum level;
  dist_sink = std::make_shared<spdlog::sinks::dist_sink_mt>();
  auto app_logger = std::make_shared<spdlog::logger>(appLogger, dist_sink);
  level = static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_app,settings::log_level_app_value).toInt());
  app_logger->set_level(level);
  spdlog::register_logger(app_logger);
  auto analyse_logger = std::make_shared<spdlog::logger>(analyseLogger, dist_sink);
  level = static_cast<spdlog::level::level_enum>(settings.value(settings::log_level_analyse,settings::log_level_analyse_value).toInt());
  analyse_logger->set_level(level);
  spdlog::register_logger(analyse_logger);
  configureLoggers();
}

void createMainwindow()
{
  QSettings settings;
#ifdef HAVE_ASTRODB
  QString driver = settings.value(astrodb::settings::database_driver,astrodb::settings::database_driver_value).toString();
  QString path = settings.value(astrodb::settings::database_name,astrodb::settings::database_name_value).toString();
  QString user = settings.value(astrodb::settings::database_user,astrodb::settings::database_user_value).toString();
  QString passwd = settings.value(astrodb::settings::database_passwd,astrodb::settings::database_passwd_value).toString();
  auto db = astrodb::Database::connect(driver.toStdString(),path.toStdString(),user.toStdString(),passwd.toStdString());
  if (!db)
  {
    QMessageBox::warning(nullptr,QApplication::applicationDisplayName(),"Failed to initialize database abckend!");
  }
#endif
  mainwindow = new MainWindow;
  setupLoggers();
  spdlog::get(appLogger)->info("Starting application");
  //  mainwindow->setActive(true);
  mainwindow->setWindowTitle("");
  if (settings.value(settings::startup_maximized,settings::startup_maximized_value).toBool())
    mainwindow->showMaximized();
  else
    mainwindow->show();
  mainwindow->startup();
  if (splash) splash->finish(mainwindow);
  splash = nullptr;
}

QPixmap prepareSplashScreen()
{
  QPixmap pixmap(":/resources/splashscreen.png");
  if (!pixmap.isNull())
  {
    QPainter p(&pixmap);
    p.save();
    p.setPen(Qt::white);
    QFont titlefont(p.font().family(),24,QFont::Bold);
    p.setFont(titlefont);
    QFontMetrics fm = p.fontMetrics();
    int x = (pixmap.width() - fm.horizontalAdvance(QApplication::applicationDisplayName())) / 2;
    int y = 2 * fm.height();
    p.drawText(x,y,QApplication::applicationDisplayName());
    y += 2 * fm.height();
    QString version = QString("Version %1.%2.%3").arg(VIEWER_VERSION_MAJOR).arg(VIEWER_VERSION_MINOR).arg(VIEWER_VERSION_PATCH);
    QFont versionfont(p.font().family(),18);
    p.setFont(versionfont);
    fm = p.fontMetrics();
    x = (pixmap.width() - fm.horizontalAdvance(version)) / 2;
    p.drawText(x,y,version);
    y += 2 * fm.height();
    QFont authorfont(p.font().family(),12);
    p.setFont(authorfont);
    fm = p.fontMetrics();
    QString author = "by Harald Bräuning";
    x = (pixmap.width() - fm.horizontalAdvance(author)) / 2;
    p.drawText(x,y,author);
    p.restore();
  }
  return pixmap;
}

int main(int argc, char *argv[])
{
  QCoreApplication::setOrganizationName("hbr");
  QCoreApplication::setApplicationName("viewer");
  QCoreApplication::setApplicationVersion(QString("%1.%2.%3").arg(VIEWER_VERSION_MAJOR).arg(VIEWER_VERSION_MINOR).arg(VIEWER_VERSION_PATCH));
  QApplication::setApplicationDisplayName("Astro View");

  QApplication a(argc, argv);

  PaletteFactory::registerDefaultPalette(QApplication::palette());

  QSettings settings;
  QString style = settings.value(settings::style,settings::style_value).toString();
  QApplication::setStyle(QStyleFactory::create(style));

  QString palette = settings.value(settings::style_palette,settings::style_palette_value).toString();
  if (!palette.isEmpty()) QApplication::setPalette(PaletteFactory::getPalette(palette));

  int splashtime = 0;
  if (settings.value(settings::startup_splashscreen,settings::startup_splashscreen_value).toBool())
  {
    splashtime = settings.value(settings::startup_splashtime,settings::startup_splashtime_value).toInt();
  }
  int64_t splashStart = 0;
  if (splashtime > 0)
  {
    QPixmap pixmap = prepareSplashScreen();
    if (!pixmap.isNull())
    {
      splash = new QSplashScreen(pixmap,Qt::WindowStaysOnTopHint);
      splash->show();
      splashStart = QDateTime::currentMSecsSinceEpoch();
      a.processEvents();
    }
  }

  if (splash)
  {
    // splash->showMessage("Discover topology...",Qt::AlignBottom,Qt::white);
    // a.processEvents();
    // splash->clearMessage();
    // a.processEvents();
    int64_t t = splashtime - (QDateTime::currentMSecsSinceEpoch() - splashStart);
    if (t < 0) t = 0;
    QTimer::singleShot(t,splash,[](){createMainwindow();});
  }
  else
  {
    createMainwindow();
  }

  /* wait for the window been shown */
  a.processEvents();
  /* startup */
  int ret = a.exec();
  // std::cout << "cleanup" << std::endl;
  // astrodb::Database::disconnectAll();
  delete mainwindow;
  return ret;
}
