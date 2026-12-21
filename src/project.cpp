#include "project.h"

const char* Project::suffix = ".prj";
const char* Project::filename_filter = "JSON Project (*.json);;BSON Project (*.bson)";


Project::Project(const QString& name, Type t):
  name(name),
  type(t)
{
}

void Project::setName(const QString& s)
{
  name = s;
}

QString Project::getName() const
{
  return name;
}

void Project::setFilename(const QString& fn)
{
  filename = fn;
}

QString Project::getFilename() const
{
  return filename;
}

Project::Type Project::getType() const
{
  return type;
}

void Project::setNotes(const QString& s)
{
  notes = s;
}

QString Project::getNotes() const
{
  return notes;
}

void Project::setImage(const QString& filename, const QImage& img, const ImageMetadata& data)
{
  imageFilename = filename;
  image = img;
  metadata = data;
}

QString Project::getImageFilename() const
{
  return imageFilename;
}

QImage Project::getImage() const
{
  return image;
}

ImageMetadata&  Project::getImageMetadata()
{
  return metadata;
}

const ImageMetadata&  Project::getImageMetadata() const
{
  return metadata;
}

Annotations& Project::getAnnotations()
{
  return annotations;
}

const Annotations& Project::getAnnotations() const
{
  return annotations;
}

Bibliography& Project::getBibliography()
{
  return bib;
}

const Bibliography& Project::getBibliography() const
{
  return bib;
}


void Project::setBodyCoordinates(std::unique_ptr<BodyCoordinates> c)
{
  bodyCoordinates = std::move(c);
}

const BodyCoordinates* Project::getBodyCoordinates() const
{
  return bodyCoordinates.get();
}

