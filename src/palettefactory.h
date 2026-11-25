#ifndef PALETTEFACTORY_H
#define PALETTEFACTORY_H

#include <QPalette>
#include <QString>
#include <vector>

class PaletteFactory
{
public:

  static std::vector<QString> getPaletteNames();

  static QPalette getPalette(const QString& name);

  static void registerDefaultPalette(const QPalette& p);

private:
  PaletteFactory();

  static QPalette darkPalette();

  static QPalette defaultPalette;
};

#endif // PALETTEFACTORY_H
