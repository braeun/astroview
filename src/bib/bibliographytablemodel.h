#ifndef BIBLIOGRAPHYTABLEMODEL_H
#define BIBLIOGRAPHYTABLEMODEL_H

#include <QAbstractTableModel>

class BibEntry;
class Bibliography;

class BibliographyTableModel : public QAbstractTableModel
{
  Q_OBJECT

public:
  explicit BibliographyTableModel(Bibliography* bib, QObject *parent = nullptr);

  Bibliography* getBibliography();

  QVariant headerData(int section,Qt::Orientation orientation,int role = Qt::DisplayRole) const override;

  int rowCount(const QModelIndex &parent = QModelIndex()) const override;

  int columnCount(const QModelIndex &parent = QModelIndex()) const override;

  QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

  // bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

  // bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

  void addEntry(const BibEntry& e);

  BibEntry getEntry(const QModelIndex &index);

  void deleteEntries(const QModelIndexList& list);

private:
  Bibliography* bib;
};

#endif // BIBLIOGRAPHYTABLEMODEL_H
