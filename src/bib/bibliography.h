#ifndef BIBLIOGRAPHY_H
#define BIBLIOGRAPHY_H

#include "bibentry.h"
#include <vector>
#include <map>

class Bibliography
{
public:
  Bibliography(bool global=false);

  bool isGlobal() const;

  bool isEmpty() const;

  void clear();

  size_t getEntryCount() const;

  const std::map<QString,BibEntry>& getEntries() const;

  bool containsEntry(const QString& key) const;

  void addEntry(const BibEntry& e);

  const BibEntry& getEntry(const QString& key) const;

  void deleteEntry(const QString& key);

  const std::vector<QString>& getKeys() const;

private:
  bool global;
  std::vector<QString> keys;
  std::map<QString, BibEntry> entries;
};

#endif // BIBLIOGRAPHY_H
