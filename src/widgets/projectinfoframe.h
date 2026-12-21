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
  void tableContextMenuRequested(const QPoint &pos);
  void notesContextMenuRequested(const QPoint &pos);
  void notesChanged();
  void editNotes();
  void newEntry();
  void deleteSelected();

  Ui::ProjectInfoFrame *ui;
  Project* project;
  QMenu* notesContextMenu;
  QMenu* tableContextMenu;

  static std::vector<const char*> standardKeys;
};

#endif // PROJECTINFOFRAME_H
