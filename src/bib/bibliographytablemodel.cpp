#include "bibliographytablemodel.h"
#include "bibliography.h"

BibliographyTableModel::BibliographyTableModel(Bibliography* bib, QObject *parent):QAbstractTableModel(parent),
  bib(bib)
{}

Bibliography* BibliographyTableModel::getBibliography()
{
  return bib;
}

static const char* headers[]{
  "Key", "Author", "Title"
};

QVariant BibliographyTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
  if (role != Qt::DisplayRole) return QAbstractTableModel::headerData(section,orientation,role);
  if (orientation == Qt::Orientation::Horizontal)
  {
    return headers[section];
  }
  return QVariant();
}

int BibliographyTableModel::rowCount(const QModelIndex &parent) const
{
  if (parent.isValid()) return 0;
  if (bib) return bib->getEntryCount();
  return 0;
}

int BibliographyTableModel::columnCount(const QModelIndex &parent) const
{
  if (parent.isValid()) return 0;
  return 3;
}

QVariant BibliographyTableModel::data(const QModelIndex &index, int role) const
{
  if (!bib) return QVariant();
  if (!index.isValid()) return QVariant();
  if (index.row() < 0) return QVariant();
  if (role == Qt::DisplayRole)
  {
    QString key = bib->getKeys()[index.row()];
    switch (index.column())
    {
      case 0:
        return bib->getEntry(key).getKey();
      case 1:
        return bib->getEntry(key).getAuthor();
      case 2:
        return bib->getEntry(key).getTitle();
    }
  }
  return QVariant();
}

// bool BibliographyTableModel::insertRows(int row, int count, const QModelIndex &parent)
// {
//   beginInsertRows(parent, row, row + count - 1);
//   // FIXME: Implement me!
//   endInsertRows();
//   return true;
// }

// bool BibliographyTableModel::removeRows(int row, int count, const QModelIndex &parent)
// {
//   beginRemoveRows(parent, row, row + count - 1);
//   // FIXME: Implement me!
//   endRemoveRows();
//   return true;
// }

void BibliographyTableModel::addEntry(const BibEntry& e)
{
  if (bib)
  {
    emit layoutAboutToBeChanged();
    bib->addEntry(e);
    emit layoutChanged();
  }
}

BibEntry BibliographyTableModel::getEntry(const QModelIndex &index)
{
  QString key = bib->getKeys()[index.row()];
  BibEntry e = bib->getEntry(key);
  return e;
}

void BibliographyTableModel::deleteEntries(const QModelIndexList& list)
{
  std::vector<QString> keys;
  for (const auto& index : list)
  {
    keys.push_back(bib->getKeys()[index.row()]);
  }
  emit layoutAboutToBeChanged();
  for (const QString& key : keys)
  {
    bib->deleteEntry(key);
  }
  emit layoutChanged();
}
