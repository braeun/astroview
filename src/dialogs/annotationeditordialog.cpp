#include "annotationeditordialog.h"
#include "ui_annotationeditordialog.h"
#include "../annotation.h"

AnnotationEditorDialog::AnnotationEditorDialog(Annotation* annotation, QWidget *parent):QDialog(parent),
  ui(new Ui::AnnotationEditorDialog),
  annotation(annotation)
{
  ui->setupUi(this);
  ui->titleLabel->setText(annotation->getText());
  QFont font;
  font.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
  font.setPointSize(10);
#ifdef HAVE_QSCINTILLA
  editor = new QsciScintilla();
  editor->setFont(font);
  // editor->setIndentationWidth(2);
  // editor->setAutoIndent(true);
  // editor->setIndentationsUseTabs(false);
  // editor->setTabIndents(true);
  // editor->setTabWidth(2);
  // editor->setIndentationsUseTabs(false);
  // editor->setMarginType(0,QsciScintilla::NumberMargin);
  // editor->setMarginWidth(0,"0000");
  editor->indicatorDefine(QsciScintilla::IndicatorStyle::FullBoxIndicator,10);
  setFocusProxy(editor);
//  connect(editor,&QsciScintilla::modificationChanged,this,&AbstractEditor::modificationChanged);
//  editor->installEventFilter(this);
#else
  editor = new QPlainTextEdit();
  editor->setFont(font);
  QFontMetrics fm(font);
  editor->setTabStopDistance(fm.horizontalAdvance("  "));
//  connect(editor,&QTextEdit::modificationChanged,this,&AbstractEditor::modificationChanged);
#endif
  ui->editorWidgetLayout->addWidget(editor,1);
}

AnnotationEditorDialog::~AnnotationEditorDialog()
{
  delete ui;
}

void AnnotationEditorDialog::accept()
{
#ifdef HAVE_QSCINTILLA
  annotation->setNotes(editor->text());
#else
  annotation->setNotes(editor->toPlainText());
#endif
  QDialog::accept();
}

