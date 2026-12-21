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
  static std::vector<const char*> standardKeys;
  static std::vector<const char*> standardHeaders;
};

#endif // IMAGEMETADATATABLEMODEL_H
