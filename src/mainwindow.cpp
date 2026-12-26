/********************************************************************************
 *                                                                              *
 * AstroView - application main window                                          *
 *                                                                              *
 * modified: 2026-12-24                                                         *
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
#include "ui_mainwindow.h"
#include "annotation.h"
#include "coordinates.h"
#include "settings.h"
#include "analyze/bodycoordinates.h"
#include "analyze/plateconstants.h"
#include "dialogs/aboutdialog.h"
#include "dialogs/annotationdialog.h"
#include "dialogs/bibliographydialog.h"
#include "dialogs/configurationdialog.h"
#include "dialogs/fitbodycoordinatesdialog.h"
#include "dialogs/fitplateconstantsdialog.h"
#include "dialogs/newprojectdialog.h"
#include "dialogs/projectinfodialog.h"
#include "dialogs/textinfodialog.h"
#include "io/annotationiohandler.h"
#include "io/io.h"
#include "io/imageiofactory.h"
#include "io/qtimageio.h"
#include "widgets/annotationframe.h"
#include "widgets/annotationsframe.h"
#include "widgets/displaycontrolframe.h"
#include "widgets/displayframe.h"
#include "widgets/imagewidget.h"
#include "widgets/logframe.h"
#include "widgets/projectinfoframe.h"
#ifdef HAVE_ASTRODB
#include <astrodb/bodyfeaturetable.h>
#include <astrodb/database.h>
#include <astrodb/settings.h>
#include <astrodb-guiqt/databasedialog.h>
#include <astrodb-guiqt/dbinfodialog.h>
#endif
#include <spdlog/spdlog.h>
#include <QCloseEvent>
#include <QDockWidget>
#include <QFileDialog>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QTextStream>

extern const char* appLogger;

extern void configureLoggers();

MainWindow::MainWindow(QWidget *parent):QMainWindow(parent),
  ui(new Ui::MainWindow),
  databaseDialog(nullptr),
  bibliographyDialog(nullptr)
{
  ui->setupUi(this);
#ifndef HAVE_ASTRODB
  ui->menuTools->removeAction(ui->actionDatabase);
  ui->menuHelp->removeAction(ui->actionDatabase_Info);
#endif
  recentProjects = QSettings().value(settings::io_recent_files).toStringList();
  for (int i=0;i<settings::io_recent_files_max_count;++i)
  {
    QAction* a = ui->menuRecent_Projects->addAction("",this,[this,i](){ openRecent(i); });
    a->setDisabled(true);
    a->setVisible(false);
    recentProjectsActions.push_back(a);
  }
  updateRecentFilesMenu();

  displayFrame = new DisplayFrame(ui->displayWidget);
  imageWidget = new ImageWidget(displayFrame);
  displayFrame->setWidget(imageWidget);
  ui->displayWidgetLayout->addWidget(displayFrame,1);

  setupDisplayControlDock();
  setupAnnotationsDock();
  setupAnnotationDock();
  setupProjectInfoDock();
  setupLoggingDock();

  projectLabel = new QLabel();
  ui->statusbar->addPermanentWidget(projectLabel);

  imageContextMenu = new QMenu(this);
  imageContextMenu->addAction("Annotate...",this,&MainWindow::annotate);

  connect(imageWidget,&ImageWidget::requestContextMenu,this,&MainWindow::showImageContextMenu);
  connect(annotationFrame,&AnnotationFrame::annotationChanged,this,[this](){ imageWidget->update(); });
  connect(annotationsFrame,&AnnotationsFrame::annotationsChanged,this,[this](){ imageWidget->update(); });
  connect(annotationsFrame,&AnnotationsFrame::annotationSelected,this,&MainWindow::annotationSelected);
  connect(displayControlWidget,&DisplayControlFrame::scale,this,[=](int s){ displayFrame->setScale(s);});
  connect(displayControlWidget,&DisplayControlFrame::brighten,this,[=](int v){ displayFrame->setBrightness(v); });
  connect(displayControlWidget,&DisplayControlFrame::overlayAnnotations,this,[=](bool flag){ imageWidget->setOverlayAnnotations(flag); });
  connect(displayControlWidget,&DisplayControlFrame::overlayGrid,this,[=](bool flag){ imageWidget->setOverlayGrid(flag); });
  connect(displayControlWidget,&DisplayControlFrame::overlayGridSpacing,this,[=](double v){ imageWidget->setOverlayGridSpacing(v); });
  connect(ui->actionNew_Project,&QAction::triggered,this,&MainWindow::create);
  connect(ui->actionOpen,&QAction::triggered,this,[this](){ open(); });
  connect(ui->actionSave,&QAction::triggered,this,&MainWindow::save);
  connect(ui->actionSave_As,&QAction::triggered,this,&MainWindow::saveAs);
  connect(ui->actionExport,&QAction::triggered,this,&MainWindow::exportToImage);
  connect(ui->actionQuit,&QAction::triggered,this,&MainWindow::close);
  connect(ui->actionReset_image,&QAction::triggered,this,&MainWindow::resetImage);
  connect(ui->actionPreferences,&QAction::triggered,this,&MainWindow::preferences);
  connect(ui->actionBody_Coordinates,&QAction::triggered,this,&MainWindow::fitBodyCoordinates);
  connect(ui->actionShow_Fit_Info,&QAction::triggered,this,&MainWindow::showCalibrationInfo);
  connect(ui->actionFit_Plate_Constants,&QAction::triggered,this,&MainWindow::fitPlateConstants);
  connect(ui->actionDatabase,&QAction::triggered,this,&MainWindow::openDatabaseDialog);
  connect(ui->actionBibliography,&QAction::triggered,this,&MainWindow::openBibliographyDialog);
  connect(ui->actionScreenshot,&QAction::triggered,this,&MainWindow::screenshot);
  connect(ui->actionProject_Info,&QAction::triggered,this,&MainWindow::showProjectInfo);
  connect(ui->actionDatabase_Info,&QAction::triggered,this,&MainWindow::showDatabaseInfo);
  connect(ui->actionAbout,&QAction::triggered,this,&MainWindow::about);
  connect(ui->actionAbout_Qt,&QAction::triggered,this,&MainWindow::aboutQt);

  QSettings settings;
  if (!settings.value(settings::startup_maximized,settings::startup_maximized_value).toBool())
  {
    if (settings.contains(settings::mainwindow_state))
    {
      restoreState(settings.value(settings::mainwindow_state).toByteArray());
    }
    if (settings.contains(settings::mainwindow_geometry))
    {
      restoreGeometry(settings.value(settings::mainwindow_geometry).toByteArray());
    }
  }
  displayFrame->setScale(displayControlWidget->getScale());
}

MainWindow::~MainWindow()
{
  QSettings settings;
  if (!settings.value(settings::startup_maximized,settings::startup_maximized_value).toBool())
  {
    settings.setValue(settings::mainwindow_state,saveState());
    settings.setValue(settings::mainwindow_geometry,saveGeometry());
  }
  delete ui;
}

void MainWindow::startup()
{
  QSettings settings;
  if (!recentProjects.empty() && settings.value(settings::startup_open_last,settings::startup_open_last_value).toBool())
  {
    /* open() changes the list -> do not use the reference returned by front() */
    QString fn = recentProjects.front();
    open(fn);
  }
}

QTextEdit* MainWindow::getBrowser()
{
  return logFrame->getBrowser();
}


void MainWindow::closeEvent(QCloseEvent *event)
{
  if (project)
  {
    if (QMessageBox::question(this,QApplication::applicationDisplayName(),
                              "Really quit?\nUnsaved data will be lost!") != QMessageBox::Yes)
    {
      event->ignore();
      return;
    }
  }
  event->accept();
}


void MainWindow::setupAnnotationsDock()
{
  QDockWidget *dockWidget = new QDockWidget(tr("Annotations"), this);
  dockWidget->setObjectName("annotations");
  dockWidget->setAllowedAreas(Qt::AllDockWidgetAreas);
  annotationsFrame = new AnnotationsFrame();
  addDockWidget(Qt::RightDockWidgetArea,dockWidget);
  dockWidget->setWidget(annotationsFrame);
  ui->menuWindow->addAction(dockWidget->toggleViewAction());
  dockWidget->toggleViewAction()->setShortcut(QKeySequence(Qt::Key_F2));
}

void MainWindow::setupAnnotationDock()
{
  QDockWidget *dockWidget = new QDockWidget(tr("Annotation"), this);
  dockWidget->setObjectName("annotation");
  dockWidget->setAllowedAreas(Qt::AllDockWidgetAreas);
  annotationFrame = new AnnotationFrame();
  addDockWidget(Qt::RightDockWidgetArea,dockWidget);
  dockWidget->setWidget(annotationFrame);
  ui->menuWindow->addAction(dockWidget->toggleViewAction());
  dockWidget->toggleViewAction()->setShortcut(QKeySequence(Qt::Key_F3));
}

void MainWindow::setupDisplayControlDock()
{
  QDockWidget *displayDockWidget = new QDockWidget(tr("Display Control"), this);
  displayDockWidget->setObjectName("display");
  displayDockWidget->setAllowedAreas(Qt::AllDockWidgetAreas);
  displayControlWidget = new DisplayControlFrame();
  addDockWidget(Qt::LeftDockWidgetArea,displayDockWidget);
  displayDockWidget->setWidget(displayControlWidget);
  ui->menuWindow->addAction(displayDockWidget->toggleViewAction());
  displayDockWidget->toggleViewAction()->setShortcut(QKeySequence(Qt::Key_F1));
}

void MainWindow::setupProjectInfoDock()
{
  QDockWidget *projectInfoDockWidget = new QDockWidget(tr("Project Info"), this);
  projectInfoDockWidget->setObjectName("metadata");
  projectInfoDockWidget->setAllowedAreas(Qt::AllDockWidgetAreas);
  projectInfoFrame = new ProjectInfoFrame();
  addDockWidget(Qt::LeftDockWidgetArea,projectInfoDockWidget);
  projectInfoDockWidget->setWidget(projectInfoFrame);
  ui->menuWindow->addAction(projectInfoDockWidget->toggleViewAction());
  projectInfoDockWidget->toggleViewAction()->setShortcut(QKeySequence(Qt::Key_F4));
}

void MainWindow::setupLoggingDock()
{
  QDockWidget *dockWidget = new QDockWidget(tr("Log Console"), this);
  dockWidget->setObjectName("logconsole");
  dockWidget->setAllowedAreas(Qt::AllDockWidgetAreas);
  logFrame = new LogFrame();
  addDockWidget(Qt::BottomDockWidgetArea,dockWidget);
  dockWidget->setWidget(logFrame);
  ui->menuWindow->addAction(dockWidget->toggleViewAction());
  dockWidget->toggleViewAction()->setShortcut(QKeySequence(Qt::Key_F10));
}

void MainWindow::updateRecentFilesMenu()
{
  for (QAction* a : recentProjectsActions)
  {
    a->setDisabled(true);
    a->setVisible(false);
  }
  for (int i=0;i<recentProjects.size();++i)
  {
    QFileInfo info(recentProjects[i]);
    QAction* a = recentProjectsActions[i];
    a->setText(info.fileName());
    a->setDisabled(false);
    a->setVisible(true);
  }
}

void MainWindow::enableMenus()
{
  ui->actionBody_Coordinates->setEnabled(project.get());
  ui->actionSave->setEnabled(project.get());
  ui->actionSave_As->setEnabled(project.get());
  ui->actionBody_Coordinates->setEnabled(project->getType()==Project::Moon);
  ui->actionShow_Fit_Info->setEnabled(project->getCalibration());
  ui->actionFit_Plate_Constants->setEnabled(project->getType()==Project::DeepSky);
  ui->actionReset_image->setEnabled(project.get());
  ui->actionProject_Info->setEnabled(project.get());
}

void MainWindow::closeProject()
{
  if (project)
  {
    if (bibliographyDialog) bibliographyDialog->setBibliography(nullptr);
    displayFrame->displayProject(nullptr);
    annotationsFrame->setAnnotations(Project::Type::Generic,nullptr);
    projectInfoFrame->setProject(nullptr);
    project.reset();
  }
}

void MainWindow::create()
{
  NewProjectDialog* d = new NewProjectDialog(this);
  if (d->exec())
  {
    QApplication::setOverrideCursor(Qt::BusyCursor);
    closeProject();
    project = io::create(d->getName(),d->getType(),d->getImageFilename());
    QApplication::restoreOverrideCursor();
    if (project)
    {
      displayFrame->displayProject(project.get());
      annotationsFrame->setAnnotations(project->getType(),&project->getAnnotations());
      projectInfoFrame->setProject(project.get());
      if (bibliographyDialog) bibliographyDialog->setBibliography(&project->getBibliography());
    }
    else
    {
      QMessageBox::warning(this,QApplication::applicationDisplayName(),"Failed to create the project!");
    }
    enableMenus();
  }
  d->deleteLater();
}

void MainWindow::openRecent(int index)
{
  if (index >= 0 && index < recentProjects.size())
  {
    /* open() changes the list -> do not use the reference returned by operator[] */
    QString fn = recentProjects[index];
    open(fn);
  }
}

void MainWindow::open()
{
  QString path = QSettings().value(settings::io_project_path,settings::io_project_path_value).toString();
  QString filter = QSettings().value(settings::io_project_filter,"").toString();
  QString fn = QFileDialog::getOpenFileName(this,QApplication::applicationDisplayName(),path,Project::filename_filter,&filter);
  if (!fn.isNull())
  {
    QSettings().setValue(settings::io_project_filter,filter);
    QFileInfo info(fn);
    QSettings().setValue(settings::io_project_path,info.absolutePath());
    open(fn);
  }
}

void MainWindow::open(const QString& fn)
{
  QApplication::setOverrideCursor(Qt::BusyCursor);
  closeProject();
  project = io::read(fn);
  QApplication::restoreOverrideCursor();
  enableMenus();
  if (!project)
  {
    spdlog::get(appLogger)->info("Failed to open "+fn.toStdString());
    QMessageBox::warning(this,QApplication::applicationDisplayName(),"Failed to open the project!");
    return;
  }
  spdlog::get(appLogger)->info("Opened project "+fn.toStdString());
  project->setFilename(fn);
  recentProjects.removeAll(fn);
  recentProjects.push_front(fn);
  while (recentProjects.size() > settings::io_recent_files_max_count)
  {
    recentProjects.pop_back();
  }
  QSettings().setValue(settings::io_recent_files,recentProjects);
  projectLabel->setText(fn);
  updateRecentFilesMenu();
  displayFrame->displayProject(project.get());
  annotationsFrame->setAnnotations(project->getType(),&project->getAnnotations());
  projectInfoFrame->setProject(project.get());
  if (bibliographyDialog) bibliographyDialog->setBibliography(&project->getBibliography());
}

void MainWindow::save()
{
  if (project)
  {
    QString filename = project->getFilename();
    if (filename.isEmpty())
    {
      saveAs();
      return;
    }
    if (io::write(filename,project.get()))
    {
      spdlog::get(appLogger)->info("Saved project to "+filename.toStdString());
      ui->statusbar->showMessage("Written data to file...",QSettings().value(settings::log_message_timeout,settings::log_message_timeout_value).toInt());
    }
    else
    {
      spdlog::get(appLogger)->error("Failed to save project to "+filename.toStdString());
      QMessageBox::warning(this,QApplication::applicationDisplayName(),"Failed to write data!");
    }
  }
}

void MainWindow::saveAs()
{
  if (project)
  {
    QString path = QSettings().value(settings::io_project_path,settings::io_project_path_value).toString();
    QString filter = QSettings().value(settings::io_project_filter,"").toString();
    QString fn = QFileDialog::getSaveFileName(this,QApplication::applicationDisplayName(),path,Project::filename_filter,&filter);
    if (!fn.isNull())
    {
      QSettings().setValue(settings::io_project_filter,filter);
      QFileInfo info(fn);
      QSettings().setValue(settings::io_project_path,info.absolutePath());
      project->setFilename(fn);
      if (io::write(fn,project.get()))
      {
        spdlog::get(appLogger)->info("Saved project to "+fn.toStdString());
        ui->statusbar->showMessage("Written data to file...",QSettings().value(settings::log_message_timeout,settings::log_message_timeout_value).toInt());
      }
      else
      {
        spdlog::get(appLogger)->error("Failed to save project to "+fn.toStdString());
        QMessageBox::warning(this,QApplication::applicationDisplayName(),"Failed to write data!");
      }
    }
  }
}

void MainWindow::exportToImage()
{
  QString path = QSettings().value(settings::io_image_path,settings::io_image_path_value).toString();
  QString fn = QFileDialog::getSaveFileName(this,QApplication::applicationDisplayName(),path,QtImageIO::getFilenameFilter());
  if (!fn.isNull())
  {
    QFileInfo info(fn);
    QSettings().setValue(settings::io_image_path,info.absolutePath());
    QPixmap img = imageWidget->grab();
//    QImage img = imageWidget->renderToImage();
    if (img.save(fn))
    {
      ui->statusbar->showMessage("Exported image to file...",QSettings().value(settings::log_message_timeout,settings::log_message_timeout_value).toInt());
    }
    else
    {
      QMessageBox::warning(this,QApplication::applicationDisplayName(),"Failed to export image!");
    }
  }
}

void MainWindow::resetImage()
{
  QString path = QSettings().value(settings::io_image_path,settings::io_image_path_value).toString();
  QString fn = project->getImageFilename();
  if (QFileInfo::exists(fn))
  {
    path = fn;
  }
  fn = QFileDialog::getOpenFileName(this,QApplication::applicationDisplayName(),path,ImageIOFactory::getInstance()->getReadFilters());
  if (!fn.isNull())
  {
    QFileInfo info(fn);
    QSettings().setValue(settings::io_image_path,info.absolutePath());
    io::reset_image(project.get(),fn);
    imageWidget->update();
    projectInfoFrame->setProject(project.get());
  }
}

void MainWindow::preferences()
{
  ConfigurationDialog *dlg = new ConfigurationDialog(this);
  int ret = dlg->exec();
  if (ret > 0)
  {
    dlg->commit();
    configureLoggers();
#ifdef HAVE_ASTRODB
    QSettings settings;
    QString driver = settings.value(astrodb::settings::database_driver,astrodb::settings::database_driver_value).toString();
    QString path = settings.value(astrodb::settings::database_name,astrodb::settings::database_name_value).toString();
    QString user = settings.value(astrodb::settings::database_user,astrodb::settings::database_user_value).toString();
    QString passwd = settings.value(astrodb::settings::database_passwd,astrodb::settings::database_passwd_value).toString();
    astrodb::Database::connect(driver.toStdString(),path.toStdString(),user.toStdString(),passwd.toStdString());
#endif
    if (bibliographyDialog)
    {
      if (QSettings().value(settings::bib_global,settings::bib_global_value).toBool() || !project)
      {
        bibliography = io::readBibliography(QSettings().value(settings::bib_global_file,"").toString());
        bibliographyDialog->setBibliography(bibliography.get());
      }
      else
      {
        bibliographyDialog->setBibliography(&project->getBibliography());
      }
    }
  }
  delete dlg;
}

void MainWindow::fitBodyCoordinates()
{
  FitBodyCoordinatesDialog* d = new FitBodyCoordinatesDialog(project->getAnnotations().getLayerNames(),this);
  if (d->exec())
  {
    if (d->getRadius() <= 1.0)
    {
      QMessageBox::warning(this,QApplication::applicationDisplayName(),"Illegal body radius specified!");
      return;
    }
    std::vector<PixelCoordinate> xy;
    std::vector<WorldCoordinate> lb;
    for (const Annotation& a : project->getAnnotations().getLayer(d->getLayer()).getAll())
    {
      if (a.getCoordinate().has_value())
      {
        xy.push_back(a.getPosition());
        lb.push_back(a.getCoordinate().value());
      }
    }
    auto bc = std::make_unique<BodyCoordinates>(d->getRadius(),d->getL0(),d->getB0());
    if (bc->fitScale(xy,lb,project->getImage().width(),project->getImage().height()))
    {
      project->setCalibration(std::move(bc));
      ui->actionShow_Fit_Info->setEnabled(true);
      imageWidget->update();
    }
  }
  d->deleteLater();
}

void MainWindow::showCalibrationInfo()
{
  TextInfoDialog* d = new TextInfoDialog(this);
  d->setTitle("Calibration");
  auto cal = project->getCalibration();
  d->setText(cal->getInfo());
  d->exec();
  d->deleteLater();
}

void MainWindow::fitPlateConstants()
{
  FitPlateConstantsDialog* d = new FitPlateConstantsDialog(project->getAnnotations().getLayerNames(),this);
  if (d->exec())
  {
    std::vector<PixelCoordinate> xy;
    std::vector<WorldCoordinate> lb;
    for (const Annotation& a : project->getAnnotations().getLayer(d->getLayer()).getAll())
    {
      if (a.getCoordinate().has_value())
      {
        xy.push_back(a.getPosition());
        lb.push_back(a.getCoordinate().value());
      }
    }
    double pixelsize = d->getPixelSize();
    auto pc = std::make_unique<PlateConstants>();
    if (pc->fit(xy,lb,project->getImage().width(),project->getImage().height(),pixelsize))
    {
      project->setCalibration(std::move(pc));
      ui->actionShow_Fit_Info->setEnabled(true);
      imageWidget->update();
    }
  }
  d->deleteLater();
}

void MainWindow::openDatabaseDialog()
{
#ifdef HAVE_ASTRODB
  if (!databaseDialog)
  {
    databaseDialog = new DatabaseDialog(this);
  }
  databaseDialog->refresh();
  databaseDialog->exec();
#endif
}

void MainWindow::openBibliographyDialog()
{
  if (!bibliographyDialog)
  {
    bibliographyDialog = new BibliographyDialog(this);
    if (QSettings().value(settings::bib_global,settings::bib_global_value).toBool() || !project)
    {
      bibliography = io::readBibliography(QSettings().value(settings::bib_global_file,"").toString());
      bibliographyDialog->setBibliography(bibliography.get());
    }
    else
    {
      bibliographyDialog->setBibliography(&project->getBibliography());
    }
  }
//  bibliographyDialog->refresh();
  bibliographyDialog->show();
}

void MainWindow::screenshot()
{
  QPixmap screenshot = grab();
  QString path = QSettings().value(settings::io_screenshot_path,settings::io_screenshot_path_value).toString();
  QString fn = QFileDialog::getSaveFileName(this,QApplication::applicationDisplayName(),path,"Portable Network Graphics(*.png)");
  if (!fn.isNull())
  {
    QFileInfo info(fn);
    QSettings().setValue(settings::io_screenshot_path,info.absolutePath());
    if (!screenshot.save(fn))
    {
      QMessageBox::warning(this,QApplication::applicationDisplayName(),tr("Failed to save screenshot!"));
    }
  }
}

void MainWindow::showProjectInfo()
{
  if (project)
  {
    ProjectInfoDialog* d = new ProjectInfoDialog(project.get(),this);
    d->exec();
    d->deleteLater();
  }
}

void MainWindow::showDatabaseInfo()
{
#ifdef HAVE_ASTRODB
  DBInfoDialog* db = new DBInfoDialog(this);
  db->exec();
  db->deleteLater();
#endif
}

void MainWindow::about()
{
  AboutDialog().exec();
}

void MainWindow::aboutQt()
{
  QMessageBox::aboutQt(this);
}



void MainWindow::showImageContextMenu(QPoint ipos, QPoint mpos)
{
  lastImagePos = ipos;
  imageContextMenu->popup(mpos);
}

void MainWindow::annotate()
{
  Annotation a({.x=lastImagePos.x(),.y=lastImagePos.y()},"");
  if (project->getCalibration())
  {
    auto lb = project->getCalibration()->fromXY(lastImagePos.x(),lastImagePos.y());
    a.setCoordinate(lb);
#ifdef HAVE_ASTRODB
    auto db = astrodb::Database::get();
    astrodb::BodyFeature f = db->getBodyFeatureTable()->getClosest("moon",lb.x,lb.y);
    a.setText(QString::fromStdString(f.getName()));
    WorldCoordinate c;
    c.x = f.getL();
    c.y = f.getB();
    a.setCoordinate(c);
#endif
  }
  AnnotationDialog* d = new AnnotationDialog(project->getType(),a,this);
  if (d->exec())
  {
    a.setText(d->getText());
    a.setNotes(d->getNotes());
    a.setCoordinate(d->getCoordinate());
    project->getAnnotations().getLayer(annotationsFrame->getSelectedLayer()).add(a);
    annotationsFrame->update();
  }
  d->deleteLater();
}

void MainWindow::annotationSelected(int layer, int row)
{
  if (layer < 0 || row < 0)
  {
    annotationFrame->setAnnotation(nullptr);
  }
  else
  {
    Annotation* a = &project->getAnnotations().getLayer(layer).at(row);
    annotationFrame->setAnnotation(a);
  }
}
