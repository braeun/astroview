/********************************************************************************
 *                                                                              *
 * AstroView - annotations                                                      *
 *                                                                              *
 * modified: 2026-12-21                                                         *
 *                                                                              *
 ********************************************************************************
 * Copyright (C) Harald Braeuning                                               *
 ********************************************************************************
 * This file is part of AstroView.                                              *
 * AstroView is free software: you can redistribute it and/or modify it         *
 * under the terms of the GNU General Public License as published by the Free   *
 * Software Foundation, either version 3 of the License, or (at your option)    *
 * any later version.                                                           *
 * AstroView is distributed in the hope that it will be useful, but             *
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for  *
 * more details.                                                                *
 * You should have received a copy of the GNU General Public License along with *
 * AstroView. If not, see <https://www.gnu.org/licenses/>.                      *
 ********************************************************************************/

#ifndef ANNOTATION_H
#define ANNOTATION_H

#include "coordinates.h"
#include <QColor>
#include <QFont>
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

  bool isActive() const;

  void setActive(bool flag);

  const QColor& getColor() const;

  void setColor(const QColor& c);

  const QFont& getFont() const;

  void setFont(const QFont& f);

  size_t size() const;

  void add(const Annotation& a);

  const Annotation& at(size_t index) const;

  Annotation& at(size_t index);

  Annotation erase(size_t index);

  const std::vector<Annotation>& getAll() const;

  void setAll(const std::vector<Annotation>& a);

  const Annotation& operator[](size_t index) const;

  Annotation& operator[](size_t index);

private:
  QString name;
  bool active;
  QColor color;
  QFont font;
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

  void addLayer(const QString& name);

  void addLayer(const AnnotationLayer& l);

  void removeLayer(size_t index);

  QStringList getLayerNames();

private:
  std::vector<AnnotationLayer> layers;
};


#endif // ANNOTATION_H
