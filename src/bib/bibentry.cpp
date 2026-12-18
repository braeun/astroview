#include "bibentry.h"

BibEntry::BibEntry()
{

}

const QString& BibEntry::getKey() const
{
  return key;
}

void BibEntry::setKey(const QString& newKey)
{
  key = newKey;
}

const QString& BibEntry::getAuthor() const
{
  return author;
}

void BibEntry::setAuthor(const QString& newAuthor)
{
  author = newAuthor;
}

const QString& BibEntry::getTitle() const
{
  return title;
}

void BibEntry::setTitle(const QString& newTitle)
{
  title = newTitle;
}

const QString& BibEntry::getPublisher() const
{
  return publisher;
}

void BibEntry::setPublisher(const QString& newPublisher)
{
  publisher = newPublisher;
}

const QString& BibEntry::getYear() const
{
  return year;
}

void BibEntry::setYear(const QString& newYear)
{
  year = newYear;
}

const QString& BibEntry::getJournal() const
{
  return journal;
}

void BibEntry::setJournal(const QString& newJournal)
{
  journal = newJournal;
}

const QString& BibEntry::getIsbn() const
{
  return isbn;
}

void BibEntry::setIsbn(const QString& newIsbn)
{
  isbn = newIsbn;
}

const QString& BibEntry::getVolume() const
{
  return volume;
}

void BibEntry::setVolume(const QString& newVolume)
{
  volume = newVolume;
}

const QString& BibEntry::getPages() const
{
  return pages;
}

void BibEntry::setPages(const QString& newPages)
{
  pages = newPages;
}

BibEntry::Type BibEntry::getType() const
{
  return type;
}

void BibEntry::setType(Type newType)
{
  type = newType;
}

QString BibEntry::format(QString fmt)
{
  QString s;
  int start = 0;
  while (start < fmt.length())
  {
    int p = fmt.indexOf('{',start);
    if (p < 0)
    {
      s += fmt.mid(start);
      start = fmt.length();
    }
    else
    {
      s += fmt.mid(start,p-start);
      start = p + 1;
      p = fmt.indexOf('}',start);
      if (p < 0)
      {
        s += '{' + fmt.mid(start);
        start = fmt.length();
      }
      else
      {
        QString token = fmt.mid(start,p-start);
        start = p + 1;
        s += getValue(token);
      }
    }
  }
  return s;
}



QString BibEntry::getValue(const QString& token)
{
  QString s = token.toLower();
  if (s == "author") return author;
  if (s == "title") return title;
  if (s == "journal") return journal;
  if (s == "volume") return volume;
  if (s == "pages") return pages;
  if (s == "publisher") return publisher;
  if (s == "year") return year;
  if (s == "isbn") return isbn;
  if (s == "type")
  {
    switch (type)
    {
      case Article:
        return "Article";
      case Book:
        return "Book";
      case Report:
        return "Report";
    }
  }
  return token;
}


