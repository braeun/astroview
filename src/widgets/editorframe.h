#ifndef EDITORFRAME_H
#define EDITORFRAME_H

#include <QFrame>

namespace Ui {
class EditorFrame;
}

class EditorFrame : public QFrame
{
  Q_OBJECT

public:
  explicit EditorFrame(QWidget *parent = nullptr);
  ~EditorFrame();

  QString getText() const;

  void setText(const QString& txt);

private:
  void toggleBold(bool checked);
  void toggleItalic(bool checked);

  Ui::EditorFrame *ui;
};

#endif // EDITORFRAME_H
