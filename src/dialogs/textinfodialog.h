#ifndef TEXTINFODIALOG_H
#define TEXTINFODIALOG_H

#include <QDialog>

namespace Ui {
class TextInfoDialog;
}

class TextInfoDialog : public QDialog
{
  Q_OBJECT

public:
  explicit TextInfoDialog(QWidget *parent = nullptr);
  ~TextInfoDialog();

  void setTitle(const QString& title);

  void setText(const QString& text);

private:
  Ui::TextInfoDialog *ui;
};

#endif // TEXTINFODIALOG_H
