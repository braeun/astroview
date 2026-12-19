#ifndef PROJECTINFOFRAME_H
#define PROJECTINFOFRAME_H

#include <QFrame>
#include <vector>

namespace Ui {
class ProjectInfoFrame;
}

class ImageMetadata;
class Project;
class QMenu;

class ProjectInfoFrame : public QFrame
{
  Q_OBJECT
public:
  explicit ProjectInfoFrame(QWidget *parent = nullptr);
  ~ProjectInfoFrame();

  void setProject(Project* project);

private:
  void contextMenuRequested(const QPoint &pos);
  void notesChanged();
  void editNotes();

  Ui::ProjectInfoFrame *ui;
  Project* project;
  QMenu* contextMenu;

  static std::vector<const char*> standardKeys;
};

#endif // PROJECTINFOFRAME_H
