#ifndef ANNOTATIONSFRAME_H
#define ANNOTATIONSFRAME_H

#include "../project.h"
#include <QFrame>

class Annotations;
class QListWidgetItem;
class QMenu;

namespace Ui {
class AnnotationsFrame;
}

class AnnotationsFrame : public QFrame
{
  Q_OBJECT
public:
  explicit AnnotationsFrame(QWidget *parent = nullptr);
  ~AnnotationsFrame();

  void setAnnotations(Project::Type type, Annotations* a);

  void update();

  int getSelectedLayer() const;

signals:
  void annotationsChanged();
  void annotationSelected(int layer, int row);

private:
  void toggleActive(QListWidgetItem *item);
  void addLayer();
  void removeLayer();
  void configureLayer();
  void contextMenuRequested(const QPoint &pos);
  void layerChanged();
  // void layerRenamed(const QString& text);
  void deleteSelected();
  void editSelected();
  void moveSelectedTo(int index);
  void copySelectedTo(int index);
  void cellChanged(int row, int col);
  void cellClicked(int row, int col);
  // void notesChanged();

  Ui::AnnotationsFrame *ui;
  Project::Type projectType;
  Annotations* annotations;
  QMenu* contextMenu;
  QList<QAction*> moveActions;
  QList<QAction*> copyActions;
  int currentLayer;
  int currentRow;
};

#endif // ANNOTATIONSFRAME_H
