#ifndef IOFACTORY_H
#define IOFACTORY_H

#include "imageiohandler.h"
#include <map>
#include <memory>

class ImageIOFactory
{
public:
  ~ImageIOFactory();

  bool isImage(QString filename);

  ImageIOHandler* getHandler(QString filename);

  QString getReadFilters() const;

  QString getWriteFilters() const;

  static ImageIOFactory* getInstance();

  static QString assertSuffix(const QString& fn, QString filter);

  static const char* filelist_filter;

  static const char* csv_filter;

  static const char* all_files_filter;

private:
  ImageIOFactory();

  ImageIOHandler* createHandler(QString filename);

  std::map<QString,ImageIOHandler*> handlers;

  static std::unique_ptr<ImageIOFactory> instance;

};

#endif // IOFACTORY_H
