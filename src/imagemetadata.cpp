/********************************************************************************
 *                                                                              *
 * AstroView - metadata for the image                                           *
 *                                                                              *
 * modified: 2026-12-12                                                         *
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

#include "imagemetadata.h"
#include <QTimeZone>

const char* ImageMetadata::keyObject = "OBJECT";
const char* ImageMetadata::keyInstrument = "INSTRUME";
const char* ImageMetadata::keyTelescope = "TELESCOP";
const char* ImageMetadata::keyObserver = "OBSERVER";
const char* ImageMetadata::keyExpTime = "EXPTIME";
const char* ImageMetadata::keyDateObs = "DATE-OBS";
const char* ImageMetadata::keyTimeObs = "TIME-OBS";
const char* ImageMetadata::keyFreeNotes = "NOTES";

ImageMetadata::ImageMetadata()
{
}

void ImageMetadata::setEntries(const std::map<QString,ImageMetadata::Entry>& map)
{
  entries = map;
}

const std::map<QString,ImageMetadata::Entry>& ImageMetadata::getEntries() const
{
  return entries;
}

void ImageMetadata::addEntry(const QString& key, const QString& value, const QString& comment)
{
  Entry entry{value,comment};
  entries[key] = entry;
}

bool ImageMetadata::hasEntry(const QString& key)
{
  return entries.find(key) != entries.end();
}

QString ImageMetadata::getValue(const QString& key) const
{
  if (entries.find(key) == entries.end()) return "";
  return entries.at(key).value;
}

void ImageMetadata::setValue(const QString& key, const QString& value)
{
  if (entries.find(key) == entries.end()) return;
  entries.at(key).value = value;
}

QString ImageMetadata::getComment(const QString& key) const
{
  if (entries.find(key) == entries.end()) return "";
  return entries.at(key).comment;
}

void ImageMetadata::setComment(const QString& key, const QString& value)
{
  if (entries.find(key) == entries.end()) return;
  entries.at(key).comment = value;
}

void ImageMetadata::setHistory(const QStringList& h)
{
  history = h;
  if (!history.empty() && history.back().trimmed().isEmpty())
  {
    history.pop_back();
  }
}

const QStringList& ImageMetadata::getHistory() const
{
  return history;
}

void ImageMetadata::addHistory(const QString& msg)
{
  history.push_back(msg);
}

void ImageMetadata::setObsDateTime(QDateTime t)
{
  addEntry(keyDateObs,t.date().toString(Qt::ISODate));
  addEntry(keyTimeObs,t.time().toString(Qt::ISODate));
}

QDateTime ImageMetadata::getObsDateTime() const
{
  QString date = getValue(keyDateObs);
  QString time = getValue(keyTimeObs);
  if (!date.isEmpty() && !time.isEmpty())
  {
    QDate d = QDate::fromString(date,Qt::ISODate);
    QTime t = QTime::fromString(time,Qt::ISODate);
    return QDateTime(d,t,QTimeZone::UTC);
  }
  return QDateTime();
}

