#ifndef BIBENTRY_H
#define BIBENTRY_H

#include <QString>

class BibEntry
{
public:

  enum Type {
    Article, Book, Report
  };

  BibEntry();

  const QString& getKey() const;

  void setKey(const QString& newKey);

  const QString& getAuthor() const;

  void setAuthor(const QString& newAuthor);

  const QString& getTitle() const;

  void setTitle(const QString& newTitle);

  const QString& getPublisher() const;

  void setPublisher(const QString& newPublisher);

  const QString& getYear() const;

  void setYear(const QString& newYear);

  const QString& getJournal() const;

  void setJournal(const QString& newJournal);

  const QString& getIsbn() const;

  void setIsbn(const QString& newIsbn);

  const QString& getVolume() const;

  void setVolume(const QString& newVolume);

  const QString& getPages() const;

  void setPages(const QString& newPages);

  Type getType() const;

  void setType(Type newType);

  QString format(QString fmt);

private:
  QString getValue(const QString& token);


  QString key;
  Type type;
  QString author;
  QString title;
  QString journal;
  QString volume;
  QString pages;
  QString publisher;
  QString year;
  QString isbn;
};

#endif // BIBENTRY_H
