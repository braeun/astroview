/********************************************************************************
 *                                                                              *
 * AstroView - metadata for the image - table model                             *
 *                                                                              *
 * modified: 2026-12-21                                                         *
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

#include "imagemetadatatablemodel.h"
#include "imagemetadata.h"

ImageMetadataTableModel::ImageMetadataTableModel(ImageMetadata* metadata, QObject *parent):QAbstractTableModel(parent),
  metadata(metadata)
{
}

QVariant ImageMetadataTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
  if (role != Qt::DisplayRole) return QAbstractTableModel::headerData(section,orientation,role);
  if (orientation == Qt::Orientation::Horizontal)
  {
    switch (section)
    {
      case 0:
        return "Property";
      case 1:
        return "Value";
      case 2:
        return "Comment";
    }
  }
  return QVariant();
}

int ImageMetadataTableModel::rowCount(const QModelIndex &parent) const
{
  if (!metadata || parent.isValid()) return 0;
  return metadata->getEntryCount();
}

int ImageMetadataTableModel::columnCount(const QModelIndex &parent) const
{
  if (parent.isValid()) return 0;
  return 3;
}

QVariant ImageMetadataTableModel::data(const QModelIndex &index, int role) const
{
  if (!index.isValid()) return QVariant();
  if (index.row() < 0) return QVariant();
  if (role == Qt::DisplayRole || role == Qt::EditRole)
  {
    switch (index.column())
    {
      case 0:
        return metadata->getKeys()[index.row()];
      case 1:
        return metadata->getValue(metadata->getKeys()[index.row()]);
      case 2:
        return metadata->getComment(metadata->getKeys()[index.row()]);
    }
  }
  return QVariant();
}


bool ImageMetadataTableModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
  if (!index.isValid()) return false;
  if (role != Qt::EditRole) return false;
  if (index.row() < 0) return false;
  QString key = metadata->getKeys()[index.row()];
  switch (index.column())
  {
    case 0:
    {
      // metadata->changeKey(key,value.toString());
      QString v = metadata->getValue(key);
      QString c = metadata->getComment(key);
      emit layoutAboutToBeChanged();
      metadata->removeEntry(key);
      metadata->addEntry(value.toString(),v,c);
      emit layoutChanged();
      return true;
    }
    case 1:
      metadata->setValue(key,value.toString());
      return true;
    case 2:
      metadata->setComment(key,value.toString());
      return true;
  }
  return false;
}


Qt::ItemFlags ImageMetadataTableModel::flags(const QModelIndex& index) const
{
  if (!index.isValid()) return Qt::ItemFlag::NoItemFlags;
  return QAbstractTableModel::flags(index) | Qt::ItemFlag::ItemIsEditable;
}

void ImageMetadataTableModel::addEntry(const QString& key, const ImageMetadata::Entry& e)
{
  if (metadata)
  {
    emit layoutAboutToBeChanged();
    metadata->addEntry(key,e.value,e.comment);
    emit layoutChanged();
  }
}


void ImageMetadataTableModel::deleteEntries(const QModelIndexList& list)
{
  std::vector<QString> keys;
  for (const auto& index : list)
  {
    keys.push_back(metadata->getKeys()[index.row()]);
  }
  emit layoutAboutToBeChanged();
  for (const QString& key : keys)
  {
    metadata->removeEntry(key);
  }
  emit layoutChanged();
}



