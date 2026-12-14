#include "bibliography.h"

Bibliography::Bibliography()
{
}

void Bibliography::clear()
{
  entries.clear();
}

size_t Bibliography::getEntryCount() const
{
  return entries.size();
}

const std::map<QString,BibEntry>& Bibliography::getEntries() const
{
  return entries;
}

void Bibliography::addEntry(const BibEntry& e)
{
  entries[e.getKey()] = e;
  keys.clear();
  for (const auto& [key,value] : entries)
  {
    keys.push_back(key);
  }
}

const BibEntry& Bibliography::getEntry(const QString& key) const
{
  return entries.at(key);
}

void Bibliography::deleteEntry(const QString& key)
{
  entries.erase(key);
  keys.clear();
  for (const auto& [key,value] : entries)
  {
    keys.push_back(key);
  }
}

const std::vector<QString>& Bibliography::getKeys() const
{
  return keys;
}


