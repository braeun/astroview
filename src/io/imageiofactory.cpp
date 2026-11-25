#include "imageiofactory.h"
#include "qtimageio.h"
#ifdef HAVE_CCFITS
#include "fitsio.h"
#endif
#ifdef HAVE_LIBRAW
#include "rawio.h"
#endif
#include <QByteArray>
#include <QDebug>
#include <QFileInfo>
#include <QImageReader>
#include <QTextStream>

const char* ImageIOFactory::filelist_filter = "File List (*.lst)";

const char* ImageIOFactory::csv_filter = "Comma Separated Values (*.csv)";

const char* ImageIOFactory::all_files_filter = "ALL Files (*)";

std::unique_ptr<ImageIOFactory> ImageIOFactory::instance;

ImageIOFactory::ImageIOFactory()
{
}

ImageIOFactory::~ImageIOFactory()
{
}

ImageIOFactory* ImageIOFactory::getInstance()
{
  if (!instance)
  {
    instance.reset(new ImageIOFactory);
  }
  return instance.get();
}

bool ImageIOFactory::isImage(QString filename)
{
  return getHandler(filename) != nullptr;
}




ImageIOHandler* ImageIOFactory::getHandler(QString filename)
{
  QString suffix = QFileInfo(filename).suffix().toLower();
  if (handlers.find(suffix) == handlers.end())
  {
    ImageIOHandler* handler = createHandler(filename);
    if (!handler) return handler;
    handlers.insert(std::make_pair(suffix,handler));
  }
  return handlers[suffix];
}

QString ImageIOFactory::getReadFilters() const
{
  QByteArray a;
  QTextStream s(&a);
  s << "All (*)";
//  s << ";;" << FitsIO::FILENAME_FILTER;
  s << ";;" << QtImageIO::getFilenameFilter();
#ifdef HAVE_CCFITS
  s << ";;" << FitsIO::getFilenameFilter();
#endif
#ifdef HAVE_LIBRAW
  s << ";;" << RawIO::FILENAME_FILTER;
#endif
  // s << ";;" << AstroImageIO::FILENAME_FILTER;
  // s << ";;" << CookbookIO::FILENAME_FILTER;
  s.flush();
  return a;
}

QString ImageIOFactory::getWriteFilters() const
{
  QByteArray a;
  QTextStream s(&a);
//  s << FitsIO::FILENAME_FILTER;
  s << ";;" << QtImageIO::getFilenameFilter();
  s.flush();
  return a;
}

QString ImageIOFactory::assertSuffix(const QString &fn, QString filter)
{
  int i = filter.lastIndexOf('(');
  if (i >= 0) filter = filter.mid(i+1);
  i = filter.lastIndexOf(')');
  if (i >= 0) filter = filter.left(i);
  QStringList suffixes = filter.split(" ",Qt::SkipEmptyParts);
  for (QString suffix : suffixes)
  {
    i = suffix.indexOf('.');
    if (i < 0) return fn;
    suffix = suffix.mid(i);
    if (fn.endsWith(suffix)) return fn;
  }
  if (suffixes.empty()) return fn;
  QString suffix = suffixes.front();
  i = suffix.indexOf('.');
  if (i < 0) return fn;
  suffix = suffix.mid(i);
  return fn + suffix;
}




ImageIOHandler* ImageIOFactory::createHandler(QString filename)
{
  QString suffix = QFileInfo(filename).suffix().toLower();
  // if (suffix == "gz") /* support for zipped fits files */
  // {
  //   QString s = QFileInfo(filename).completeSuffix().toLower();
  //   if (s == "fts.gz" || s == "fit.gz" || s == "fits.gz") return new FitsIO;
  // }
  // if (suffix == "fts" || suffix == "fit" || suffix == "fits") return new FitsIO;
  // if (suffix == "pa" || suffix == "p1") return new CookbookIO;
  // if (suffix == "aimg") return new AstroImageIO;
#ifdef HAVE_CCFITS
  if (FitsIO::handlesFilename(filename))
  {
    return new FitsIO(filename);
  }
#endif
#ifdef HAVE_LIBRAW
  auto rawio = new RawIO;
  if (rawio->handlesFile(filename)) return rawio;
#endif
  if (QtImageIO::handlesFilename(filename)) return new QtImageIO(filename);
  return nullptr;
}

