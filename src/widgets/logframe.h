/********************************************************************************
 *                                                                              *
 * capture - logging widget                                                     *
 *                                                                              *
 * modified: 2026-10-21                                                         *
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

#ifndef LOGFRAME_H
#define LOGFRAME_H

#include <QFrame>

class QMenu;
class QTextEdit;

namespace Ui {
class LogFrame;
}

class LogFrame : public QFrame
{
  Q_OBJECT

public:
  explicit LogFrame(QWidget *parent = nullptr);
  ~LogFrame();

  // void add(const QtMsgType type, const QString &message);

  // /**
  //  * @brief Return the last message.
  //  *
  //  * The message returned is the formatted message but without any markups
  //  * like font weight or color. If the last message was a debug message
  //  * and showing debug messages is turned off, an empty string is returned.
  //  * @return the last message
  //  */
  // const QString& getLastMessage() const;

  // void settingsChanged();

  QTextEdit* getBrowser();

private:
  void contextMenuRequested(const QPoint &pos);
  void save();

  Ui::LogFrame *ui;
  QMenu* contextMenu;
  bool showTimestamp;
  int maxLines;
  QString lastMessage;
};

#endif // LOGFRAME_H
