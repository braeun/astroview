#include "annotationjsonio.h"
#include "json.hpp"
#include "../annotation.h"
#include <QFileInfo>
#include <QDir>
#include <filesystem>
#include <fstream>

AnnotationJsonIO::AnnotationJsonIO()
{
}

bool AnnotationJsonIO::write(const QString& imgFilename, const Annotations& annotations)
{
  nlohmann::json json;
  nlohmann::json jlayers;
  for (size_t i=0;i<annotations.getLayerCount();++i)
  {
    auto& l = annotations.getLayer(i);
    nlohmann::json jl;
    jl["name"] = l.getName().toStdString();
    nlohmann::json ja;
    for (const auto& a : l.getAnnotations())
    {
      nlohmann::json jan;
      jan["x"] = a.getPosition().x;
      jan["y"] = a.getPosition().y;
      jan["text"] = a.getText().toStdString();
      jan["notes"] = a.getNotes().toStdString();
      if (a.getXOffsetText().has_value())
      {
        jan["xoffsettext"] = a.getXOffsetText().value();
      }
      if (a.getYOffsetText().has_value())
      {
        jan["yoffsettext"] = a.getYOffsetText().value();
      }
      if (a.getCoordinate().has_value())
      {
        nlohmann::json jc;
        jc["x"] = a.getCoordinate().value().x;
        jc["y"] = a.getCoordinate().value().y;
        jan["coordinate"] = jc;
      }
      ja.push_back(jan);
    }
    jl["annotations"] = ja;
    jlayers.push_back(jl);
  }
  json["layers"] = jlayers;
  QFileInfo info(imgFilename);
  QDir dir = info.absoluteDir();
  QString filename = dir.absoluteFilePath(info.baseName()+".ann");
  std::ofstream s(filename.toStdString());
  if (!s.fail())
  {
    s << std::setw(2) << json;
    s.close();
    return true;
  }
  return false;
}

bool AnnotationJsonIO::read(const QString& imgFilename, Annotations& annotations)
{
  QFileInfo info(imgFilename);
  QDir dir = info.absoluteDir();
  QString filename = dir.absoluteFilePath(info.baseName()+".ann");
  if (!std::filesystem::exists(filename.toStdString()))
  {
    //    throw std::runtime_error("File '"+filename.toStdString()+"' not found");
    return false;
  }
  std::ifstream is(filename.toStdString());
  nlohmann::json json = nlohmann::json::parse(is);
  is.close();
  Annotations a;
  if (json.contains("layers"))
  {
    a.clear();
    for (auto& jl : json.at("layers"))
    {
      AnnotationLayer layer;
      layer.setName(QString::fromStdString(jl.value("name","Layer")));
      if (jl.contains("annotations"))
      {
        for (auto& ja : jl.at("annotations"))
        {
          int x = ja.value("x",-1);
          int y = ja.value("y",-1);
          std::string txt = ja.value("text","");
          Annotation a({.x=x,.y=y},QString::fromStdString(txt));
          std::string notes = ja.value("notes","");
          a.setNotes(QString::fromStdString(notes));
          if (ja.contains("xoffsettext"))
          {
            a.setXOffsetText(std::optional<int>(ja.at("xoffsettext").get<int>()));
          }
          if (ja.contains("yoffsettext"))
          {
            a.setYOffsetText(std::optional<int>(ja.at("yoffsettext").get<int>()));
          }
          if (ja.contains("coordinate"))
          {
            const auto& jc = ja.at("coordinate");
            WorldCoordinate c;
            c.x = jc.value("x",0.0);
            c.y = jc.value("y",0.0);
            a.setCoordinate(c);
          }
          layer.addAnnotation(a);
        }
      }
      a.addLayer(layer);
    }
  }
  annotations = a;
  return true;
}


