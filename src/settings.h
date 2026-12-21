#ifndef SETTINGS_H
#define SETTINGS_H

namespace settings {

extern const char* bib_autocopy_insert;
extern bool bib_autocopy_insert_value;
extern const char* bib_global;
extern bool bib_global_value;
extern const char* bib_global_file;
extern const char* bib_export_path;
extern const char* bib_export_filter;
extern const char* bib_format_insert;
extern const char* bib_format_insert_value;

extern const char* display_text_offset_x;
extern const int display_text_offset_value_x;
extern const char* display_text_offset_y;
extern const int display_text_offset_value_y;

extern const char* io_image_path;
extern const char* io_image_path_value;
extern const char* io_project_path;
extern const char* io_project_path_value;
extern const char* io_project_filter;
extern const char* io_save_backup;
extern bool io_save_backup_value;
extern const char* io_recent_files;
extern const int io_recent_files_max_count;
extern const char* io_screenshot_path;
extern const char* io_screenshot_path_value;

extern const char* log_message_timeout;
extern const int log_message_timeout_value;
extern const char* log_path;
extern const char* log_level_app;
extern const int log_level_app_value;
extern const char* log_level_analyse;
extern const int log_level_analyse_value;
extern const char* log_level_widget;
extern const int log_level_widget_value;
extern const char* log_level_file;
extern const int log_level_file_value;
extern const char* log_maxlines;
extern const int log_maxlines_value;
extern const char* log_maxfilesize;
extern const int log_maxfilesize_value;
extern const char* log_maxfiles;
extern const int log_maxfiles_value;
extern const char* log_rot_hour;
extern const int log_rot_hour_value;
extern const char* log_rot_minute;
extern const int log_rot_minute_value;
extern const char* log_filename;
extern const char* log_filename_value;
extern const char* log_filetype;
extern const int log_filetype_value;

extern const char* mainwindow_state;
extern const char* mainwindow_geometry;

extern const char* setting_path;

extern const char* startup_maximized;
extern const bool startup_maximized_value;
extern const char* startup_open_last;
extern const bool startup_open_last_value;
extern const char* startup_splashscreen;
extern const bool startup_splashscreen_value;
extern const char* startup_splashtime;
extern const int startup_splashtime_value;

extern const char* style;
extern const char* style_value;
extern const char* style_palette;
extern const char* style_palette_value;

} // namespace settings

#endif // SETTINGS_H
