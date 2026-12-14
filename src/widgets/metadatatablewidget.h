#ifndef METADATATABLEWIDGET_H
#define METADATATABLEWIDGET_H

#include <QWidget>
#include <vector>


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

  void setData(ImageMetadata* data);

private:
  void notesChanged();

  Ui::MetadataTableWidget *ui;
  ImageMetadata* data;

  static std::vector<const char*> standardKeys;
};

#endif // METADATATABLEWIDGET_H
