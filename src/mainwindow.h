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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "project.h"
#include <bib/bibliography.h>
#include <QList>
#include <QMainWindow>
#include <memory>

class AnnotationFrame;
class AnnotationsFrame;
class BibliographyDialog;
class DatabaseDialog;
class DisplayControlFrame;
class DisplayFrame;
class ImageWidget;
class LogFrame;
class ProjectInfoFrame;
class QAction;
class QLabel;
class QMenu;
class QTextEdit;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
  Q_OBJECT
public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

  void startup();

  QTextEdit* getBrowser();

protected:
  void closeEvent(QCloseEvent* event) override;

private:
  void setupAnnotationsDock();
  void setupAnnotationDock();
  void setupDisplayControlDock();
  void setupProjectInfoDock();
  void setupLoggingDock();
  void updateRecentFilesMenu();
  void enableMenus();
  void closeProject();
  void create();
  void openRecent(int index);
  void open();
  void open(const QString& fn);
  void save();
  void saveAs();
  void exportToImage();
  void resetImage();
  void preferences();
  void fitBodyCoordinates();
  void showCalibrationInfo();
  void fitPlateConstants();
  void openDatabaseDialog();
  void openBibliographyDialog();
  void screenshot();
  void showProjectInfo();
  void showDatabaseInfo();
  void about();
  void aboutQt();
  void showImageContextMenu(QPoint ipos, QPoint mpos);
  void annotate();
  void annotationSelected(int layer, int row);

  Ui::MainWindow *ui;
  DisplayFrame* displayFrame;
  ImageWidget* imageWidget;
  AnnotationsFrame* annotationsFrame;
  AnnotationFrame* annotationFrame;
  DisplayControlFrame* displayControlWidget;
  DatabaseDialog* databaseDialog;
  ProjectInfoFrame* projectInfoFrame;
  LogFrame* logFrame;
  QMenu* imageContextMenu;
  QLabel* projectLabel;
  std::unique_ptr<Project> project;
  QPoint lastImagePos;
  QStringList recentProjects;
  QList<QAction*> recentProjectsActions;
  std::unique_ptr<Bibliography> bibliography;
  BibliographyDialog* bibliographyDialog;
};
#endif // MAINWINDOW_H
