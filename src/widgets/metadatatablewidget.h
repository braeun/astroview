#ifndef METADATATABLEWIDGET_H
#define METADATATABLEWIDGET_H

#include <QWidget>


namespace Ui {
class MetadataTableWidget;
}

class ImageMetadata;

class MetadataTableWidget : public QWidget
{
  Q_OBJECT

public:
  explicit MetadataTableWidget(QWidget *parent = nullptr);
  ~MetadataTableWidget();

  void clear();

  void setData(const ImageMetadata& data);

private:
  Ui::MetadataTableWidget *ui;
};

#endif // METADATATABLEWIDGET_H
