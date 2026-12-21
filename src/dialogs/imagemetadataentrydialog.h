#ifndef IMAGEMETADATAENTRYDIALOG_H
#define IMAGEMETADATAENTRYDIALOG_H

#include <QDialog>

namespace Ui {
class ImageMetadataEntryDialog;
}

class ImageMetadataEntryDialog : public QDialog
{
  Q_OBJECT

public:
  explicit ImageMetadataEntryDialog(QWidget *parent = nullptr);
  ~ImageMetadataEntryDialog();

  QString getKey() const;

  QString getValue() const;

  QString getComment() const;

private:
  Ui::ImageMetadataEntryDialog *ui;
};

#endif // IMAGEMETADATAENTRYDIALOG_H
