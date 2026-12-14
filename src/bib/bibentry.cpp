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
