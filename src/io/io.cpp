#include "annotationiohandler.h"
#include "imageiofactory.h"
#include "json.hpp"
#include "../project.h"
#include "../settings.h"
#include "../analyze/bodycoordinates.h"
#include "../analyze/plateconstants.h"
#include "../bib/bibliography.h"
#include <spdlog/spdlog.h>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <filesystem>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <fstream>
#include <memory>

extern const char* appLogger;

namespace io {

std::string getHomePath()
{
  struct passwd *pw = getpwuid(getuid());
  return pw->pw_dir;
}

std::string getUserDataPath()
{
  std::filesystem::path p(getHomePath());
  p /= ".local";
  p /= "share";
  p /= "astrodb";
  if (!std::filesystem::exists(p))
  {
    std::filesystem::create_directories(p);
  }
  return p.string();
}



std::unique_ptr<Project> create(const QString& name, Project::Type type, const QString& imageFilename)
{
  std::unique_ptr<Project> project;
  ImageIOHandler* handler = ImageIOFactory::getInstance()->getHandler(imageFilename);
  if (handler)
  {
    QImage img = handler->readImage();
    if (!img.isNull())
    {
      project = std::make_unique<Project>(name,type);
      ImageMetadata data = handler->readMetadata();
      project->setImage(imageFilename,img,data);
    }
    else
    {
      spdlog::get(appLogger)->warn("Failed to read image: "+imageFilename.toStdString());
    }
  }
  else
  {
    spdlog::get(appLogger)->warn("Unknown image format: "+imageFilename.toStdString());
  }
  return project;
}

void reset_image(Project* project, const QString& imageFilename)
{
  ImageIOHandler* handler = ImageIOFactory::getInstance()->getHandler(imageFilename);
  if (handler)
  {
    QImage img = handler->readImage();
    if (!img.isNull())
    {
      ImageMetadata data = handler->readMetadata();
      project->setImage(imageFilename,img,data);
      spdlog::get(appLogger)->info("Reset image to {}",imageFilename.toStdString());
    }
    else
    {
      spdlog::get(appLogger)->warn("Failed to read image {}",imageFilename.toStdString());
    }
  }
  else
  {
    spdlog::get(appLogger)->warn("Unknown image format {}",imageFilename.toStdString());
  }
}

nlohmann::json write(const Annotations& annotations)
{
  nlohmann::json json;
  nlohmann::json jlayers;
  for (size_t i=0;i<annotations.getLayerCount();++i)
  {
    auto& l = annotations.getLayer(i);
    nlohmann::json jl;
    jl["name"] = l.getName().toStdString();
    jl["active"] = l.isActive();
    jl["color"] = l.getColor().name().toStdString();
    nlohmann::json jf;
    jf["family"] = l.getFont().family().toStdString();
    jf["size"] = l.getFont().pointSize();
    jf["weight"] = l.getFont().weight();
    jf["italic"] = l.getFont().italic();
    jl["font"] = jf;
    nlohmann::json ja;
    for (const auto& a : l.getAll())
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
  return json;
}

nlohmann::json write(const ImageMetadata& data)
{
  nlohmann::json json;
  nlohmann::json ji;
  for (const auto& [key,entry] : data.getEntries())
  {
    nlohmann::json jd;
    jd["key"] = key.toStdString();
    jd["value"] = entry.value.toStdString();
    jd["comment"] = entry.comment.toStdString();
    ji.push_back(jd);
  }
  json["data"] = ji;
  nlohmann::json jh;
  for (const auto& hist : data.getHistory())
  {
    jh.push_back(hist.toStdString());
  }
  json["history"] = jh;
  return json;
}

nlohmann::json write(const Bibliography& bib)
{
  nlohmann::json json;
  nlohmann::json je;
  for (const auto& [key,entry] : bib.getEntries())
  {
    nlohmann::json jd;
    jd["key"] = entry.getKey().toStdString();
    jd["type"] = static_cast<int>(entry.getType());
    jd["author"] = entry.getAuthor().toStdString();
    jd["title"] = entry.getTitle().toStdString();
    jd["journal"] = entry.getJournal().toStdString();
    jd["volume"] = entry.getVolume().toStdString();
    jd["pages"] = entry.getPages().toStdString();
    jd["publisher"] = entry.getPublisher().toStdString();
    jd["year"] = entry.getYear().toStdString();
    jd["isbn"] = entry.getIsbn().toStdString();
    je.push_back(jd);
  }
  json["entries"] = je;
  return json;
}

// nlohmann::json write(const BodyCoordinates* bc)
// {
//   nlohmann::json json;
//   json["l0"] = bc->getL0();
//   json["b0"] = bc->getB0();
//   json["r"] = bc->getR();
//   json["imgwidth"] = bc->getImgWidth();
//   json["imgheight"] = bc->getImgHeight();
//   json["xneg"] = bc->getXNeg();
//   json["yneg"] = bc->getYNeg();
//   json["scale"] = bc->getScale();
//   json["angle"] = bc->getAngle();
//   json["rms"] = bc->getRms();
//   auto m = bc->getM();
//   nlohmann::json jm;
//   jm.push_back(m[0][0]);
//   jm.push_back(m[0][1]);
//   jm.push_back(m[0][2]);
//   jm.push_back(m[1][0]);
//   jm.push_back(m[1][1]);
//   jm.push_back(m[1][2]);
//   json["m"] = jm;
//   return json;
// }

bool write(const QString& filename, const Project* project)
{
  bool purejson = filename.endsWith(".json");
  nlohmann::json json;
  json["name"] = project->getName().toStdString();
  json["type"] = project->getType();
  json["notes"] = project->getNotes().toStdString();
  json["annotations"] = write(project->getAnnotations());
  json["bibliography"] = write(project->getBibliography());
  if (project->getCalibration())
  {
    json[project->getCalibration()->getId()] = project->getCalibration()->toJson();
  }
  nlohmann::json ji;
  ji["filename"] = project->getImageFilename().toStdString();
  ji["imagemetadata"] = write(project->getImageMetadata());
  auto img = project->getImage();
  ji["width"] = img.width();
  ji["height"] = img.height();
  ji["format"] = img.format();
  ji["bytesperline"] = img.bytesPerLine();
  if (purejson)
  {
    QFileInfo pinfo(filename);
    QFileInfo finfo(filename);
    QString imagefilename = pinfo.absolutePath() + "/" + finfo.fileName();
    if (imagefilename != project->getImageFilename())
    {
      QFile::copy(project->getImageFilename(),imagefilename);
      ji["filename"] = imagefilename.toStdString();
    }
  }
  else
  {
    std::vector<uint8_t> data;
    data.resize(img.sizeInBytes());
    memcpy(data.data(),img.bits(),img.sizeInBytes());
    ji["pixels"] = nlohmann::json::binary(data,128);
  }
  json["image"] = ji;
  std::string fn = filename.toStdString();
  if (std::filesystem::exists(fn) && QSettings().value(settings::io_save_backup,settings::io_save_backup_value).toBool())
  {
    std::error_code ec;
    std::string fnbackup = fn + '~';
    if (!std::filesystem::copy_file(fn,fnbackup,std::filesystem::copy_options::overwrite_existing,ec))
    {
      spdlog::get(appLogger)->warn("Failed to create backup: {}",ec.message());
    }
  }
  if (purejson)
  {
    std::ofstream s(fn);
    if (!s.fail())
    {
      s << std::setw(2) << json;
      s.close();
      return true;
    }
  }
  else
  {
    std::ofstream s(fn,std::ios::binary);
    if (!s.fail())
    {
      auto v = nlohmann::json::to_bson(json);
      s.write((const char*)v.data(),v.size());
      s.close();
      return true;
    }
  }
  return false;
}




// std::map<QString, QString> keyTranslations{
//   { "OBJECT", ImageMetadata::keyObject },
//   { "INSTRUME", ImageMetadata::keyInstrument },
//   { "TELESCOP", ImageMetadata::keyTelescope },
//   { "OBSERVER", ImageMetadata::keyObserver },
//   { "EXPTIME", ImageMetadata::keyExpTime },
//   { "DATE-OBS", ImageMetadata::keyDateObs },
//   { "TIME-OBS", ImageMetadata::keyTimeObs },
// };



void read(const nlohmann::json& json, Annotations& annotations)
{
  Annotations a;
  if (json.contains("layers"))
  {
    a.clear();
    for (auto& jl : json.at("layers"))
    {
      AnnotationLayer layer;
      layer.setName(QString::fromStdString(jl.value("name","Layer")));
      layer.setActive(jl.value("active",true));
      layer.setColor(QColor(jl.value("color","#FFFF00").c_str()));
      if (jl.contains("font"))
      {
        auto& jf = jl.at("font");
        QString family = QString::fromStdString(jf.value("family","Helvetia"));
        int size = jf.value("size",10);
        int weight = jf.value("weight",QFont::Weight::Normal);
        bool italic = jf.value("italic",false);
        layer.setFont(QFont(family,size,weight,italic));
      }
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
          layer.add(a);
        }
      }
      a.addLayer(layer);
    }
  }
  annotations = a;
}

ImageMetadata readImageMetadata(const nlohmann::json& json)
{
  ImageMetadata data;
  if (json.contains("data"))
  {
    std::map<QString,ImageMetadata::Entry> entries;
    for (const auto& j : json.at("data"))
    {
      QString key = QString::fromStdString(j.value("key",""));
      // if (keyTranslations.find(key) != keyTranslations.end())
      // {
      //   key = keyTranslations.at(key);
      // }
      if (!key.isEmpty())
      {
        ImageMetadata::Entry entry;
        entry.value = QString::fromStdString(j.value("value",""));
        entry.comment = QString::fromStdString(j.value("comment",""));
        entries[key] = entry;
      }
    }
    data.setEntries(entries);
  }
  return data;
}

void read(nlohmann::json json, Bibliography& bib)
{
  bib.clear();
  if (json.contains("entries"))
  {
    for (const auto& tmp : json.at("entries"))
    {
      BibEntry e;
      e.setKey(QString::fromStdString(tmp.value("key","")));
      e.setType(static_cast<BibEntry::Type>(tmp.value("type",BibEntry::Book)));
      e.setAuthor(QString::fromStdString(tmp.value("author","")));
      e.setTitle(QString::fromStdString(tmp.value("title","")));
      e.setJournal(QString::fromStdString(tmp.value("journal","")));
      e.setVolume(QString::fromStdString(tmp.value("volume","")));
      e.setPages(QString::fromStdString(tmp.value("pages","")));
      e.setPublisher(QString::fromStdString(tmp.value("publisher","")));
      e.setYear(QString::fromStdString(tmp.value("year","")));
      e.setIsbn(QString::fromStdString(tmp.value("isbn","")));
      bib.addEntry(e);
    }
  }
}

// std::unique_ptr<BodyCoordinates> readBodyCoordinates(const nlohmann::json& json)
// {
//   double r = json.value("r",0.0);
//   double l0 = json.value("l0",0.0);
//   double b0 = json.value("b0",0.0);
//   auto bc = std::make_unique<BodyCoordinates>(r,l0,b0);
//   bc->setImgWidth(json.value("imgwidth",0));
//   bc->setImgHeight(json.value("imgheight",0));
//   bc->setXNeg(json.value("xneg",false));
//   bc->setYNeg(json.value("yneg",false));
//   bc->setScale(json.value("scale",0.0));
//   bc->setAngle(json.value("angle",0.0));
//   bc->setRms(json.value("rms",0.0));
//   std::vector<std::vector<double>> m{{1,0,0},{0,1,0}};
//   auto tmp = json["m"];
//   m[0][0] = tmp[0].get<double>();
//   m[0][1] = tmp[1].get<double>();
//   m[0][2] = tmp[2].get<double>();
//   m[1][0] = tmp[3].get<double>();
//   m[1][1] = tmp[4].get<double>();
//   m[1][2] = tmp[5].get<double>();
//   bc->setM(m);
//   return bc;
// }

std::unique_ptr<Project> read(const QString& filename)
{
  if (!std::filesystem::exists(filename.toStdString()))
  {
    spdlog::get(appLogger)->warn("Project not found: "+filename.toStdString());
    return std::unique_ptr<Project>();
  }
  bool purejson = filename.endsWith(".json");
  nlohmann::json json;
  if (purejson)
  {
    std::ifstream is(filename.toStdString());
    json = nlohmann::json::parse(is);
    is.close();
  }
  else
  {
    std::ifstream is(filename.toStdString(),std::ios::binary);
    json = nlohmann::json::from_bson(is);
    is.close();
  }
  try
  {
    QString name = QString::fromStdString(json.at("name").get<std::string>());
    Project::Type type = json.value("type",Project::Type::Generic);
    auto project = std::make_unique<Project>(name,type);
    project->setNotes(QString::fromStdString(json.value("notes","")));
    if (json.contains("annotations"))
    {
      read(json.at("annotations"),project->getAnnotations());
    }
    if (json.contains("bibliography"))
    {
      read(json.at("bibliography"),project->getBibliography());
    }
    if (json.contains(BodyCoordinates::ID))
    {
      auto bc = BodyCoordinates::fromJson(json.at(BodyCoordinates::ID));
      project->setCalibration(std::move(bc));
    }
    else if (json.contains(PlateConstants::ID))
    {
      auto pc = PlateConstants::fromJson(json.at(PlateConstants::ID));
      project->setCalibration(std::move(pc));
    }
    if (json.contains("image"))
    {
      const auto& ji = json["image"];
      QString imageFilename = QString::fromStdString(ji.value("filename",""));
      ImageMetadata metadata;
      if (ji.contains("imagemetadata"))
      {
        metadata = readImageMetadata(ji.at("imagemetadata"));
      }
      if (purejson)
      {
        ImageIOHandler* handler = ImageIOFactory::getInstance()->getHandler(imageFilename);
        if (handler)
        {
          QImage img = handler->readImage();
          if (!img.isNull())
          {
            ImageMetadata data = handler->readMetadata();
            project->setImage(imageFilename,img,metadata);
          }
        }
      }
      else
      {
        int w = ji.value("width",0);
        int h = ji.value("height",0);
        int fmt = ji.value("format",QImage::Format_Grayscale8);
        int bytesPerLine = ji.value("bytesperline",0);
        const auto& jp = ji["pixels"];
//        QImage img(jp.get_binary().data(),w,h,bytesPerLine,QImage::Format(fmt));
        QImage img(w,h,QImage::Format(fmt));
        memcpy(img.bits(),jp.get_binary().data(),img.sizeInBytes());
        project->setImage(imageFilename,img,metadata);
      }
      return project;
    }
  }
  catch (const std::exception& ex)
  {
    spdlog::get(appLogger)->warn("Failed to open project: "+std::string(ex.what()));
  }
  return std::unique_ptr<Project>();
}




bool writeBibliography(const QString& filename, const Bibliography* bib)
{
  nlohmann::json json;
  json["bibliography"] = write(*bib);
  std::string fn = filename.toStdString();
  if (fn.empty())
  {
    fn = getUserDataPath() + "/bibliography.json";
  }
  if (std::filesystem::exists(fn))
  {
    std::error_code ec;
    std::string fnbackup = fn + '~';
    if (!std::filesystem::copy_file(fn,fnbackup,std::filesystem::copy_options::overwrite_existing,ec))
    {
      spdlog::get(appLogger)->warn("Failed to create backup: {}",ec.message());
    }
  }
  std::ofstream s(fn);
  if (!s.fail())
  {
    s << std::setw(2) << json;
    s.close();
    spdlog::get(appLogger)->info("Wrote global bibliography: {}",fn);
    return true;
  }
  spdlog::get(appLogger)->warn("Failed to write global bibliography: {}",fn);
  return false;
}

std::unique_ptr<Bibliography> readBibliography(const QString& filename)
{
  auto bib = std::make_unique<Bibliography>(true);
  std::string fn = filename.toStdString();
  if (fn.empty())
  {
    fn = getUserDataPath() + "/bibliography.json";
  }
  if (!std::filesystem::exists(fn))
  {
    spdlog::get(appLogger)->warn("Bibliography not found: "+fn);
    return bib;
  }
  std::ifstream is(fn);
  nlohmann::json json = nlohmann::json::parse(is);
  is.close();
  try
  {
    read(json.at("bibliography"),*bib);
  }
  catch (const std::exception& ex)
  {
    spdlog::get(appLogger)->warn("Failed to read global bibliography: "+std::string(ex.what()));
  }
  return bib;
}


} // namespace io
