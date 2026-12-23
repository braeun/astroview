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

#ifndef IMAGEMETADATATABLEMODEL_H
#define IMAGEMETADATATABLEMODEL_H

#include <QAbstractTableModel>
#include "imagemetadata.h"

class ImageMetadataTableModel : public QAbstractTableModel
{
  Q_OBJECT
public:
  explicit ImageMetadataTableModel(ImageMetadata* metadata, QObject *parent = nullptr);

  virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

  virtual int rowCount(const QModelIndex &parent = QModelIndex()) const override;

  virtual int columnCount(const QModelIndex &parent = QModelIndex()) const override;

  virtual QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

  virtual bool setData(const QModelIndex& index, const QVariant& value, int role) override;

  virtual Qt::ItemFlags flags(const QModelIndex& index) const override;

  void addEntry(const QString& key, const ImageMetadata::Entry& e);

  void deleteEntries(const QModelIndexList& list);

private:
  ImageMetadata* metadata;
};

#endif // IMAGEMETADATATABLEMODEL_H
