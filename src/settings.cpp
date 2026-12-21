#include "settings.h"
#include <spdlog/spdlog.h>

namespace settings {

const char* bib_autocopy_insert = "bibliography/autocopy";
bool bib_autocopy_insert_value = true;
const char* bib_export_path = "bibliography/exportpath";
const char* bib_export_filter = "bibliography/exportfilter";
const char* bib_format_insert = "bibliography/format/insert";
const char* bib_format_insert_value = "{author}, {title}";
const char* bib_global = "bibliography/global";
bool bib_global_value = false;
const char* bib_global_file = "bibliography/globalfile";

const char* display_text_offset_x = "display/text/offsetx";
const int display_text_offset_value_x = 5;
const char* display_text_offset_y = "display/text/offsety";
const int display_text_offset_value_y = 5;

const char* io_image_path = "io/path";
const char* io_image_path_value = ".";
const char* io_project_path = "io/projectpath";
const char* io_project_path_value = ".";
const char* io_project_filter = "io/projectfilter";
const char* io_save_backup = "io/savebackup";
bool io_save_backup_value = true;
const char* io_recent_files = "io/recentfiles";
const int io_recent_files_max_count = 10;
const char* io_screenshot_path = "io/screenshotpath";
const char* io_screenshot_path_value = ".";

const char* log_message_timeout = "log/messagetimeout";
const int log_message_timeout_value = 5000;
const char* log_path = "log/path";
const char* log_level_app = "log/level/app";
const int log_level_app_value = spdlog::level::level_enum::info;
const char* log_level_analyse = "log/level/analyse";
const int log_level_analyse_value = spdlog::level::level_enum::info;
const char* log_level_widget = "log/level/widget";
const int log_level_widget_value = spdlog::level::level_enum::trace;
const char* log_level_file = "log/level/file";
const int log_level_file_value = spdlog::level::level_enum::trace;
const char* log_maxlines = "log/maxlines";
const int log_maxlines_value = 1000;
const char* log_maxfilesize = "log/maxfilesize";
const int log_maxfilesize_value = 100 * 1000;
const char* log_maxfiles = "log/maxfiles";
const int log_maxfiles_value = 3;
const char* log_rot_hour = "log/rothour";
const int log_rot_hour_value = 0;
const char* log_rot_minute = "log/rotminute";
const int log_rot_minute_value = 0;
const char* log_filename = "log/filename";
const char* log_filename_value = "log.txt";
const char* log_filetype = "log/filetype";
const int log_filetype_value = 2;


const char* mainwindow_state = "mainwindow/state";
const char* mainwindow_geometry = "mainwindow/geometry";

const char* setting_path = "setting/path";

const char* startup_maximized = "startup/maximized";
const bool startup_maximized_value = true;
const char* startup_open_last = "startup/openlast";
const bool startup_open_last_value = false;
const char* startup_splashscreen = "startup/splashscreen";
const bool startup_splashscreen_value = true;
const char* startup_splashtime = "startup/splashtime";
const int startup_splashtime_value = 2000;

const char* style = "style/style";
const char* style_value = "fusion";
const char* style_palette = "style/palette";
const char* style_palette_value = "";

} // namespace settings
