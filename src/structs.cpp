#include "structs.h"

QString CameraInfo::toString() const
{
  QString s;
  s.append("Host        : ").append(host).append('\n');
  s.append("Driver      : ").append(driver).append('\n');
  s.append("Model       : ").append(model).append('\n');
  s.append("Max. width  : ").append(QString::number(maxWidth)).append(" px\n");
  s.append("Max. height : ").append(QString::number(maxHeight)).append(" px\n");
  s.append("Bits/pixel  : ").append(QString::number(bitspp)).append("\n");
  s.append("Pixel size x: ").append(QString::number(pixelsize_x*1.0E6)).append(" µm\n");
  s.append("Pixel size y: ").append(QString::number(pixelsize_y*1.0E6)).append(" µm\n");
  s.append("Video stream: ").append(providesVideoStream?"true":"false").append("\n");
  return s;
}




std::map<ImageWriterData::Format,QString> ImageWriterData::extensions{
  { PNG, "png" },
  { JPG, "jpg" },
  { BMP, "bmp" },
  { AIMG, "aimg" },
  { FITS, "fts" },
  { RAW, "" }
};
