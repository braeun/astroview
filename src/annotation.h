#ifndef ANNOTATION_H
#define ANNOTATION_H

#include "coordinates.h"
#include <QPoint>
#include <QString>
#include <optional>
#include <vector>

class Annotation
{
public:
  Annotation();
  Annotation(const PixelCoordinate& pos, const QString& text);
  ~Annotation() = default;

  PixelCoordinate getPosition() const;

  void setPosition(const PixelCoordinate& p);

  // int getX() const;

  // void setX(int v);

  // int getY() const;

  // void setY(int v);

  QPoint getPoint() const;

  std::optional<int> getXOffsetText() const;

  void setXOffsetText(std::optional<int> v);

  std::optional<int> getYOffsetText() const;

  void setYOffsetText(std::optional<int> v);

  const QString& getText() const;

  void setText(const QString& s);

  const QString& getNotes() const;

  void setNotes(const QString& s);

  std::optional<WorldCoordinate> getCoordinate() const;

  void setCoordinate(std::optional<WorldCoordinate> c);

private:
  // int x;
  // int y;
  PixelCoordinate pos;
  std::optional<int> xOffsetText;
  std::optional<int> yOffsetText;
  QString text;
  QString notes;
  std::optional<WorldCoordinate> coordinate;
};


class AnnotationLayer
{
public:
  AnnotationLayer();
  AnnotationLayer(const QString& name);
  ~AnnotationLayer() = default;

  void setName(const QString& s);

  QString getName() const;

  void addAnnotation(const Annotation& a);

  const Annotation& getAnnotation(size_t index) const;

  Annotation& getAnnotation(size_t index);

  const std::vector<Annotation>& getAnnotations() const;

  void setAnnotations(const std::vector<Annotation>& a);

private:
  QString name;
  std::vector<Annotation> annotations;
};



class Annotations
{
public:
  Annotations();
  ~Annotations() = default;

  void clear();

  size_t getLayerCount() const;

  AnnotationLayer& getLayer(size_t index);

  const AnnotationLayer& getLayer(size_t index) const;

  void addLayer(const AnnotationLayer& l);

  void addAnnotation(size_t layer, const Annotation& a);

private:
  std::vector<AnnotationLayer> layers;
};


#endif // ANNOTATION_H
