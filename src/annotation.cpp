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

#include "annotation.h"

Annotation::Annotation()
{
}

Annotation::Annotation(const PixelCoordinate& pos, const QString& text):
  pos(pos),
  text(text)
{
}

PixelCoordinate Annotation::getPosition() const
{
  return pos;
}

void Annotation::setPosition(const PixelCoordinate& p)
{
  pos = p;
}

QPoint Annotation::getPoint() const
{
  return QPoint(pos.x,pos.y);
}

std::optional<int> Annotation::getXOffsetText() const
{
  return xOffsetText;
}

void Annotation::setXOffsetText(std::optional<int> v)
{
  xOffsetText = v;
}

std::optional<int> Annotation::getYOffsetText() const
{
  return yOffsetText;
}

void Annotation::setYOffsetText(std::optional<int> v)
{
  yOffsetText = v;
}

const QString& Annotation::getText() const
{
  return text;
}

void Annotation::setText(const QString& s)
{
  text = s;
}

const QString& Annotation::getNotes() const
{
  return notes;
}

void Annotation::setNotes(const QString& s)
{
  notes = s;
}

std::optional<WorldCoordinate> Annotation::getCoordinate() const
{
  return coordinate;
}

void Annotation::setCoordinate(std::optional<WorldCoordinate> c)
{
  coordinate = c;
}









AnnotationLayer::AnnotationLayer()
{
}

AnnotationLayer::AnnotationLayer(const QString& name):
  name(name),
  active(true),
  color(Qt::yellow)
{
}

void AnnotationLayer::setName(const QString& s)
{
  name = s;
}

QString AnnotationLayer::getName() const
{
  return name;
}

bool AnnotationLayer::isActive() const
{
  return active;
}

void AnnotationLayer::setActive(bool flag)
{
  active = flag;
}

const QColor& AnnotationLayer::getColor() const
{
  return color;
}

void AnnotationLayer::setColor(const QColor& c)
{
  color = c;
}

const QFont& AnnotationLayer::getFont() const
{
  return font;
}

void AnnotationLayer::setFont(const QFont& f)
{
  font = f;
}

size_t AnnotationLayer::size() const
{
  return annotations.size();
}

void AnnotationLayer::add(const Annotation& a)
{
  annotations.push_back(a);
}

const Annotation& AnnotationLayer::at(size_t index) const
{
  return annotations.at(index);
}

Annotation& AnnotationLayer::at(size_t index)
{
  return annotations.at(index);
}

Annotation AnnotationLayer::erase(size_t index)
{
  Annotation a = annotations.at(index);
  annotations.erase(annotations.begin()+index);
  return a;
}

const std::vector<Annotation>& AnnotationLayer::getAll() const
{
  return annotations;
}

void AnnotationLayer::setAll(const std::vector<Annotation>& a)
{
  annotations = a;
}

const Annotation& AnnotationLayer::operator[](size_t index) const
{
  return at(index);
}

Annotation& AnnotationLayer::operator[](size_t index)
{
  return at(index);
}






Annotations::Annotations()
{
  layers.push_back(AnnotationLayer("Layer 1"));
}

void Annotations::clear()
{
  layers.clear();
}

size_t Annotations::getLayerCount() const
{
  return layers.size();
}

AnnotationLayer& Annotations::getLayer(size_t index)
{
  return layers.at(index);
}

const AnnotationLayer& Annotations::getLayer(size_t index) const
{
  return layers.at(index);
}

void Annotations::addLayer(const QString &name)
{
  layers.push_back(AnnotationLayer(name));
}

void Annotations::addLayer(const AnnotationLayer &l)
{
  layers.push_back(l);
}

void Annotations::removeLayer(size_t index)
{
  layers.erase(layers.begin()+index);
}

QStringList Annotations::getLayerNames()
{
  QStringList list;
  for (const auto& layer : layers)
  {
    list.push_back(layer.getName());
  }
  return list;
}


