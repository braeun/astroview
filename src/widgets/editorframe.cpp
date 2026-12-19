#include "editorframe.h"
#include "ui_editorframe.h"

EditorFrame::EditorFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::EditorFrame)
{
  ui->setupUi(this);
  connect(ui->boldButton,&QPushButton::clicked,this,&EditorFrame::toggleBold);
}

EditorFrame::~EditorFrame()
{
  delete ui;
}

QString EditorFrame::getText() const
{
  return ui->textEdit->toMarkdown();
}

void EditorFrame::setText(const QString& txt)
{
  ui->textEdit->setMarkdown(txt);
}

void EditorFrame::toggleBold(bool checked)
{
  QTextCharFormat fmt;
  fmt.setFontWeight(checked ? QFont::Bold : QFont::Normal);
  ui->textEdit->mergeCurrentCharFormat(fmt);
}

void EditorFrame::toggleItalic(bool checked)
{
  QTextCharFormat fmt;
  fmt.setFontItalic(checked);
  ui->textEdit->mergeCurrentCharFormat(fmt);
}
