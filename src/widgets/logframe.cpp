/********************************************************************************
 *                                                                              *
 * viewer - logging widget                                                      *
 *                                                                              *
 * modified: 2026-11-22                                                         *
 *                                                                              *
 ********************************************************************************
 * Copyright (C) Harald Braeuning                                               *
 ********************************************************************************
 * This file is part of capture.                                                *
 * capture is free software: you can redistribute it and/or modify it           *
 * under the terms of the GNU General Public License as published by the Free   *
 * Software Foundation, either version 3 of the License, or (at your option)    *
 * any later version.                                                           *
 * capture is distributed in the hope that it will be useful, but               *
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for  *
 * more details.                                                                *
 * You should have received a copy of the GNU General Public License along with *
 * imca. If not, see <https://www.gnu.org/licenses/>.                           *
 ********************************************************************************/

#include "logframe.h"
#include "ui_logframe.h"
#include "../settings.h"
#include <QSettings>
#include <QFileDialog>
#include <QFile>
#include <QMenu>
#include <QSettings>
#include <QTextStream>
#include <QTime>

LogFrame::LogFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::LogFrame),
  showTimestamp(true),
  maxLines(1000),
  lastMessage("")
{
  ui->setupUi(this);
  contextMenu = new QMenu();
  contextMenu->addAction(ui->actionSave);
  contextMenu->addSeparator();
  contextMenu->addAction(ui->actionSelect_All);
  contextMenu->addAction(ui->actionCopy);
  contextMenu->addSeparator();
  contextMenu->addAction(ui->actionClear);
  connect(ui->actionSave,&QAction::triggered,this,&LogFrame::save);
  connect(ui->logBrowser,&QTextEdit::customContextMenuRequested,this,&LogFrame::contextMenuRequested);
//  settingsChanged();
}

LogFrame::~LogFrame()
{
  delete ui;
}

// void LogFrame::add(const QtMsgType type, const QString &message)
// {
//   QString line = "";
//   if (showTimestamp)
//   {
//     QTime time = QTime::currentTime();
//     line += "[" + time.toString(Qt::ISODateWithMs) + "] ";
//   }
//   lastMessage = line + message;
//   switch (type)
//   {
//     case QtMsgType::QtInfoMsg:
//       line += "<b>"+message+"</b>";
//       break;
//     case QtMsgType::QtWarningMsg:
//       line += "<b><span style=\"color:darkorange\">"+message+"</span></b>";
//       break;
//     case QtMsgType::QtCriticalMsg:
//     case QtMsgType::QtFatalMsg:
//       line += "<b><span style=\"color:red\">"+message+"</span></b>";
//       break;
//     default:
//       line += message;
//       break;
//   }
//   ui->logBrowser->append(line);
//   if (ui->logBrowser->document()->blockCount() > maxLines)
//   {
//     QTextCursor c = ui->logBrowser->textCursor();
//     c.setPosition(0);
//     c.movePosition(QTextCursor::MoveOperation::Down,QTextCursor::MoveMode::KeepAnchor);
//     c.removeSelectedText();
//   }
// }

// const QString& LogFrame::getLastMessage() const
// {
//   return lastMessage;
// }

// void LogFrame::settingsChanged()
// {
//   QSettings settings;
//   showTimestamp = settings.value(setting::log_timestamp,setting::log_timestamp_value).toBool();
//   maxLines = settings.value(setting::log_maxlines,setting::log_maxlines_value).toInt();
//   int n = ui->logBrowser->document()->blockCount() - maxLines;
//   if (n > 0)
//   {
//     QTextCursor c = ui->logBrowser->textCursor();
//     c.setPosition(0);
//     c.movePosition(QTextCursor::MoveOperation::Down,QTextCursor::MoveMode::KeepAnchor,n);
//     c.removeSelectedText();
//   }
// }

QTextEdit* LogFrame::getBrowser()
{
  return ui->logBrowser;
}



void LogFrame::contextMenuRequested(const QPoint &pos)
{
  contextMenu->popup(ui->logBrowser->mapToGlobal(pos));
}

void LogFrame::save()
{
  QSettings settings;
  QString path = settings.value(settings::log_path,".").toString();
  QString fn = QFileDialog::getSaveFileName(this,QApplication::applicationDisplayName(),path,"Plain Text (*.txt);;HTML (*.html");
  if (!fn.isNull())
  {
    QFile file(fn);
    if (file.open(QFile::WriteOnly))
    {
      if (fn.endsWith("html"))
      {
        file.write(ui->logBrowser->toHtml().toUtf8());
      }
      else
      {
        file.write(ui->logBrowser->toPlainText().toUtf8());
      }
    }
    file.close();
  }
}


