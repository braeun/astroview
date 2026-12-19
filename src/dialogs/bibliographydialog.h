#ifndef BIBLIOGRAPHYDIALOG_H
#define BIBLIOGRAPHYDIALOG_H

#include <QDialog>

namespace Ui {
class BibliographyDialog;
}

class Bibliography;
class BibliographyTableModel;
class QMenu;

class BibliographyDialog : public QDialog
{
  Q_OBJECT

public:
  explicit BibliographyDialog(QWidget *parent = nullptr);
  ~BibliographyDialog();

  void setBibliography(Bibliography* bib);

private:
  void contextMenuRequested(const QPoint &pos);
  void commitEntry();
  void clearInput();
  void entrySelected(const QModelIndex& index);
  void copySelectedAsString();
  void deleteSelected();
  void exportBibliography();
  void importBibliography();

  Ui::BibliographyDialog *ui;
  BibliographyTableModel* model;
  QMenu* contextMenu;
};

#endif // BIBLIOGRAPHYDIALOG_H
