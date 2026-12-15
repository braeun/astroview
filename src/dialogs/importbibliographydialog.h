#ifndef IMPORTBIBLIOGRAPHYDIALOG_H
#define IMPORTBIBLIOGRAPHYDIALOG_H

#include <QDialog>

namespace Ui {
class ImportBibliographyDialog;
}

class ImportBibliographyDialog : public QDialog
{
  Q_OBJECT
public:

  enum Mode { Cancel, Ignore, Overwrite };

  explicit ImportBibliographyDialog(const QString& fn, int newEntries, int dupEntries, QWidget *parent = nullptr);
  ~ImportBibliographyDialog();

  Mode getMode() const;

private:
  void execute(Mode mode);

  Ui::ImportBibliographyDialog *ui;
  Mode mode;
};

#endif // IMPORTBIBLIOGRAPHYDIALOG_H
