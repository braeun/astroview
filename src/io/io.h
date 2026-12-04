#ifndef IO_H
#define IO_H

#include "../project.h"
#include <QFileInfo>
#include <memory>

namespace io {

extern std::unique_ptr<Project> create(const QString& name, Project::Type type, const QString& imageFilename);

extern void reset_image(Project* project, const QString& imageFilename);

extern bool write(const QString& filename, const Project* project);

extern std::unique_ptr<Project> read(const QString& filename);

} // namespace io

#endif // IO_H
