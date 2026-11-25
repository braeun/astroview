#include "qtimageio.h"
#include <QFileInfo>
#include <QImageReader>

QtImageIO::QtImageIO(const QString& filename):ImageIOHandler(filename)
{
}

QImage QtImageIO::readImage()
{
  if (image.isNull())
  {
    read();
  }
  return image;
}

ImageMetadata QtImageIO::readMetadata()
{
  if (image.isNull())
  {
    read();
  }
  return metadata;
}

QString QtImageIO::getFilenameFilter()
{
  QStringList filterParts;
  QString allSupportedFilesPattern;
  for (const auto& format : QImageReader::supportedImageFormats())
  {
    QString fmt = QString::fromLatin1(format).toLower();
    QString pattern = QString("*.%1").arg(fmt);
    filterParts << QString("%1 Files (%2)").arg(fmt.toUpper(), pattern);
    allSupportedFilesPattern += pattern + " ";
  }
  return "All Supported Images (" + allSupportedFilesPattern.trimmed() + ");;" + filterParts.join(";;");
}

bool QtImageIO::handlesFilename(const QString& filename)
{
  QString suffix = QFileInfo(filename).suffix().toLower();
  for (const auto& format : QImageReader::supportedImageFormats())
  {
    QString fmt = QString::fromLatin1(format).toLower();
    if (suffix == fmt) return true;
  }
  return false;
}


void QtImageIO::read()
{
  image = QImage(filename);
  if (!image.isNull())
  {
#ifdef HAVE_EXIV2
    readExif(filename,&metadata);
#endif
  }
}



#ifdef HAVE_EXIV2
#include <exiv2/exiv2.hpp>

void QtImageIO::readExif(QString filename, ImageMetadata* data)
{
  /* cannot handle files inside the Qt resource system */
  if (filename.startsWith(":")) return;
  auto image = Exiv2::ImageFactory::open(filename.toStdString());
  if (image.get() == nullptr) return;
  image->readMetadata();
  const Exiv2::ExifData &exifData = image->exifData();
  if (exifData.empty()) return;
  Exiv2::ExifData::const_iterator pos;
  //  pos = exifData.findKey(Exiv2::ExifKey("Exif.Image.Orientation"));
  //  if (pos != exifData.end())
  //  {
  //    switch (pos->value().toLong())
  //    {
  //      case 3:
  //        orientation = 180;
  //        break;
  //      case 6:
  //        orientation = 90;
  //        break;
  //      case 8:
  //        orientation = 270;
  //        break;
  //    }
  //  }
  pos = Exiv2::dateTimeOriginal(exifData);
  if (pos == exifData.end()) pos = exifData.findKey(Exiv2::ExifKey("Exif.Image.DateTime"));
  if (pos != exifData.end())
  {
    QStringList list = QString::fromStdString(pos->value().toString()).split(" ");
    if (!list.isEmpty())
    {
      if (list.size() > 1)
      {
        QDate date = QDate::fromString(list[0].replace(":","-"),Qt::ISODate);
        QTime time = QTime::fromString(list[1]);
        data->setObsDateTime(QDateTime(date,time));
      }
      else
      {
        QDateTime date = QDateTime::fromString(QString::fromStdString(pos->value().toString()),Qt::ISODate);
        data->setObsDateTime(date);
      }
    }
  }
  //  pos = exifData.findKey(Exiv2::ExifKey("Exif.Image.Make"));
  //  if (pos != exifData.end()) addTag(MAKE,QString::fromStdString(pos->value().toString()),"Make");
  pos = Exiv2::model(exifData);
  if (pos != exifData.end()) data->addEntry(ImageMetadata::keyInstrument,QString::fromStdString(pos->value().toString()));
  pos = Exiv2::lensName(exifData);
  if (pos != exifData.end()) data->addEntry(ImageMetadata::keyTelescope,QString::fromStdString(pos->value().toString()));
  pos = exifData.findKey(Exiv2::ExifKey("Exif.Photo.Photographer"));
  if (pos == exifData.end()) pos = exifData.findKey(Exiv2::ExifKey("Exif.Photo.CameraOwnerName"));
  if (pos == exifData.end()) pos = exifData.findKey(Exiv2::ExifKey("Exif.Canon.OwnerName"));
  if (pos != exifData.end())
    data->addEntry(ImageMetadata::keyObserver,QString::fromStdString(pos->value().toString()));
  pos = Exiv2::exposureTime(exifData);
  if (pos != exifData.end()) data->addEntry(ImageMetadata::keyExpTime,QString::number(pos->value().toFloat()));
  //  pos = exifData.findKey(Exiv2::ExifKey("Exif.Image.ISOSpeedRatings"));
  //  if (pos != exifData.end()) addTag(ISO,QString::fromStdString(pos->value().toString()),"ISOSpeedRatings");
  image->clearMetadata();
  image.reset();
}

void QtImageIO::writeExif(QString filename, const ImageMetadata& data)
{
  try
  {
    auto image = Exiv2::ImageFactory::open(filename.toStdString());
    image->readMetadata();
    Exiv2::ExifData& exifData = image->exifData();
    Exiv2::AsciiValue sv(data.getValue(ImageMetadata::keyObserver).toStdString());
    exifData.add(Exiv2::ExifKey("Exif.Photo.CameraOwnerName"),&sv);
    exifData.add(Exiv2::ExifKey("Exif.Photo.Photographer"),&sv);
    sv = Exiv2::AsciiValue(data.getValue(ImageMetadata::keyInstrument).toStdString());
    exifData.add(Exiv2::ExifKey("Exif.Image.Model"),&sv);
    sv = Exiv2::AsciiValue(data.getValue(ImageMetadata::keyTelescope).toStdString());
    exifData.add(Exiv2::ExifKey("Exif.Photo.LensModel"),&sv);
    sv = Exiv2::AsciiValue(data.getObsDateTime().toString(Qt::ISODate).toStdString());
    exifData.add(Exiv2::ExifKey("Exif.Image.DateTimeOriginal"),&sv);
    Exiv2::FloatValue fv(data.getValue(ImageMetadata::keyExpTime).toFloat());
    exifData.add(Exiv2::ExifKey("Exif.Photo.ExposureTime"),&fv);
    image->writeMetadata();
  }
  catch (const Exiv2::Error& err)
  {
    std::ostringstream os;
    os << err;
    qWarning() << os.str().c_str();
  }
}

#endif
