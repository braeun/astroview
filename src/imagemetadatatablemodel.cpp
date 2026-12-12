#include "imagemetadatatablemodel.h"
#include "imagemetadata.h"

std::vector<const char*> ImageMetadataTableModel::standardKeys{
  ImageMetadata::keyObject,
  ImageMetadata::keyDateObs,
  ImageMetadata::keyTimeObs,
  ImageMetadata::keyObserver,
  ImageMetadata::keyTelescope,
  ImageMetadata::keyInstrument,
  ImageMetadata::keyExpTime
};

std::vector<const char*> ImageMetadataTableModel::standardHeaders{
  "Object", "Date", "Time", "Observer", "Telescope", "Camera", "Exp.Time"
};

ImageMetadataTableModel::ImageMetadataTableModel(ImageMetadata* metadata, QObject *parent):QAbstractTableModel(parent),
  metadata(metadata)
{
}

QVariant ImageMetadataTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
  if (role != Qt::DisplayRole) return QAbstractTableModel::headerData(section,orientation,role);
  if (orientation == Qt::Orientation::Vertical)
  {
    return standardHeaders[section];
  }
  else
  {
    switch (section)
    {
      case 0:
        return "Value";
      case 1:
        return "Comment";
    }
  }
  return QVariant();
}

int ImageMetadataTableModel::rowCount(const QModelIndex &parent) const
{
  if (!metadata || parent.isValid()) return 0;
  return 7;
}

int ImageMetadataTableModel::columnCount(const QModelIndex &parent) const
{
  if (parent.isValid()) return 0;
  return 2;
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
        return metadata->getValue(standardKeys[index.row()]);
      case 1:
        return metadata->getComment(standardKeys[index.row()]);
    }
  }
  return QVariant();
}


bool ImageMetadataTableModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
  if (!index.isValid()) return false;
  if (role != Qt::EditRole) return false;
  if (index.row() < 0) return false;
  switch (index.column())
  {
    case 0:
      metadata->setValue(standardKeys[index.row()],value.toString());
      return true;
    case 1:
      metadata->setComment(standardKeys[index.row()],value.toString());
      return true;
  }
  return false;
}


Qt::ItemFlags ImageMetadataTableModel::flags(const QModelIndex& index) const
{
  if (!index.isValid()) return Qt::ItemFlag::NoItemFlags;
  return Qt::ItemFlag::ItemIsEnabled | Qt::ItemFlag::ItemIsEditable;
}
