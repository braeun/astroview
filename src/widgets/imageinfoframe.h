#ifndef IMAGEINFOFRAME_H
#define IMAGEINFOFRAME_H

#include <QFrame>
#include <vector>

namespace Ui {
class ImageInfoFrame;
}

class ImageMetadata;

class ImageInfoFrame : public QFrame
{
  Q_OBJECT
public:
  explicit ImageInfoFrame(QWidget *parent = nullptr);
  ~ImageInfoFrame();

  void setData(ImageMetadata* data);

private:
  void notesChanged();

  Ui::ImageInfoFrame *ui;
  ImageMetadata* data;

  static std::vector<const char*> standardKeys;
};

#endif // IMAGEINFOFRAME_H
