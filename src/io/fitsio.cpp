#include "fitsio.h"
#include <CCfits/CCfits>
#include <CCfits/FITSUtil.h>
#include <QFileInfo>

static const char* filename_filter = "FITS Image (*.fts *.fit *.fits *.fts.gz *.fit.gz *.fits.gz)";

std::map<QString,QString> FitsIO::keyTranslations{
  { "OBJECT", ImageMetadata::keyObject },
  { "INSTRUME", ImageMetadata::keyInstrument },
  { "TELESCOP", ImageMetadata::keyTelescope },
  { "OBSERVER", ImageMetadata::keyObserver },
  { "EXPTIME", ImageMetadata::keyExpTime },
  { "DATE-OBS", ImageMetadata::keyDateObs },
  { "TIME-OBS", ImageMetadata::keyTimeObs },
};

FitsIO::FitsIO(const QString& filename):ImageIOHandler(filename)
{
}

QImage FitsIO::readImage()
{
  if (image.isNull())
  {
    read();
  }
  return image;
}

ImageMetadata FitsIO::readMetadata()
{
  if (image.isNull())
  {
    read();
  }
  return metadata;
}

QString FitsIO::getFilenameFilter()
{
  return filename_filter;
}

bool FitsIO::handlesFilename(const QString& filename)
{
  QString suffix = QFileInfo(filename).suffix().toLower();
  if (suffix == "gz") /* support for zipped fits files */
  {
    QString s = QFileInfo(filename).completeSuffix().toLower();
    if (s == "fts.gz" || s == "fit.gz" || s == "fits.gz") return true;
  }
  if (suffix == "fts" || suffix == "fit" || suffix == "fits") return true;
  return false;
}



void FitsIO::read()
{
  try
  {
    CCfits::FITS fits(filename.toStdString());
    fits.pHDU().readAllKeys();
    const std::map<std::string,CCfits::Keyword*>& keywords = fits.pHDU().keyWord();
    std::string v;
    //    QString date = "";
    //    QString time = "";
    for (const auto& entry : keywords)
    {
      QString key = QString::fromStdString(entry.first);
      if (keyTranslations.find(key) != keyTranslations.end())
      {
        key = keyTranslations.at(key);
      }
      if (entry.second->keytype() == CCfits::Tlogical)
      {
        bool flag;
        flag = entry.second->value(flag);
        metadata.addEntry(key,flag?"T":"F",QString::fromStdString(entry.second->comment()));
      }
      else
      {
        metadata.addEntry(key,QString::fromStdString(entry.second->value(v)),QString::fromStdString(entry.second->comment()));
      }
    }
    QString history = QString::fromStdString(fits.pHDU().history());
    metadata.setHistory(history.split("\n"));
    if (fits.pHDU().axes() >= 2)
    {
      readHDU(&fits.pHDU());
    }
    if (fits.pHDU().extend())
    {
      for (size_t i=1;i<=fits.extension().size();++i)
      {
        std::string v;
        fits.extension(i).readKey("XTENSION",v);
        if (v.find("IMAGE") == std::string::npos) continue;
        readHDU(&fits.extension(i));
        /* only loading the first image is supported */
        break;
      }
    }
  }
  catch (CCfits::FitsException& ex)
  {
    throw std::runtime_error(ex.message());
  }

}

void FitsIO::readHDU(CCfits::HDU* hdu)
{
  if (hdu->axes() < 2) return;
  long w = hdu->axis(0);
  long h = hdu->axis(1);
  long depth = 1;
  if (hdu->axes() > 2) depth = hdu->axis(2);
  if (depth == 1)
  {
    std::valarray<float> a;
    if (dynamic_cast<CCfits::PHDU*>(hdu))
      dynamic_cast<CCfits::PHDU*>(hdu)->read(a,1,w*h);
    else if (dynamic_cast<CCfits::ExtHDU*>(hdu))
      dynamic_cast<CCfits::ExtHDU*>(hdu)->read(a,1,w*h);
    else
      return;
    image = QImage(static_cast<int>(w),static_cast<int>(h),QImage::Format_ARGB32);
    float min = a.min();
    float max = a.max();
    if (max <= min) max = min + 1;
    float scale = 256 / (max - min);
    uint32_t* ptr = (uint32_t*)image.bits();
    for (int i=0;i<image.width()*image.height();++i)
    {
      uint32_t v = (uint32_t)(std::round((a[i]-min)*scale));
      if (v > 0xFF) v = 0xFF;
      *ptr++ = 0xFF000000 + (v << 16)  + (v << 8)  + (v);
    }
  }
  else if (depth == 3)
  {
    std::valarray<float> a[3];
    int64_t first = 1;
    for (int i=0;i<depth;++i)
    {
      if (dynamic_cast<CCfits::PHDU*>(hdu))
        dynamic_cast<CCfits::PHDU*>(hdu)->read(a[i],first,w*h);
      else if (dynamic_cast<CCfits::ExtHDU*>(hdu))
        dynamic_cast<CCfits::ExtHDU*>(hdu)->read(a[i],first,w*h);
      else
        return;
      first += w * h;
    }
    image = QImage(static_cast<int>(w),static_cast<int>(h),QImage::Format_ARGB32);
    float min = std::min(a[0].min(),std::min(a[1].min(),a[2].min()));
    float max = std::max(a[0].max(),std::max(a[1].max(),a[2].max()));
    if (max <= min) max = min + 1;
    float scale = 256 / (max - min);
    uint32_t* ptr = (uint32_t*)image.bits();
    for (int i=0;i<image.width()*image.height();++i)
    {
      int r = (int)(std::round((a[0][i]-min)*scale));
      if (r > 0xFF) r = 0xFF;
      int g = (int)(std::round((a[1][i]-min)*scale));
      if (g > 0xFF) g = 0xFF;
      int b = (int)(std::round((a[2][i]-min)*scale));
      if (b > 0xFF) g = 0xFF;
      *ptr++ = 0xFF000000 + ((static_cast<uint32_t>(r) & 0xFF) << 16)  + ((static_cast<uint32_t>(g) & 0xFF) << 8)  + (static_cast<uint32_t>(b) & 0xFF);
    }
  }
  ImageMetadata data;
  if (dynamic_cast<CCfits::ExtHDU*>(hdu))
  {
    hdu->readAllKeys();
    const std::map<std::string,CCfits::Keyword*>& keywords = hdu->keyWord();
    std::string v;
    if (keywords.find("INHERIT") != keywords.end())
    {
      bool flag;
      if (keywords.at("INHERIT")->value(flag))
      {
        data = metadata;
      }
    }
    for (const auto& entry : keywords)
    {
      QString key = QString::fromStdString(entry.first);
      if (keyTranslations.find(key) != keyTranslations.end())
      {
        key = keyTranslations.at(key);
      }
      if (entry.second->keytype() == CCfits::Tlogical)
      {
        bool flag;
        flag = entry.second->value(flag);
        data.addEntry(key,flag?"T":"F",QString::fromStdString(entry.second->comment()));
      }
      else
      {
        data.addEntry(key,QString::fromStdString(entry.second->value(v)),QString::fromStdString(entry.second->comment()));
      }
    }
    QString history = QString::fromStdString(hdu->history());
    data.setHistory(history.split("\n"));
    metadata = data;
  }
}


