#ifndef CCM1Q_DRIVER_SOURCE_H
#define CCM1Q_DRIVER_SOURCE_H

#include "driver_streams.h"

enum { PRESUMED_SOURCE_LIMIT = 1026, SOURCE_NAME_STORAGE = 1032 };

typedef int (*SourcePositionHook)(unsigned int flags);

extern char presumed_file_name[SOURCE_NAME_STORAGE];
extern char source_file_name[SOURCE_NAME_STORAGE];
extern int diagnostic_position;
extern SourcePositionHook source_position_hook;

char *set_presumed_source(char *name);
int format_current_position(unsigned int flags);
void clear_source_name_hook(void);
extern char srcpath_directory[1028];
void begin_source_file(CompilerStream *stream, char *presumed_source, int keyword_mode);
void note_source_directory(char *source);
char *join_path(char *directory, char *path);

char *environment_value(const char *variable_name);
int is_absolute_path(const char *path);
int file_accessible(const char *file_name, int access_mode);
void next_path_element(const char **cursor, const char **element, unsigned int *length);
void find_on_path(int access_mode, const char *name, const char *paths,
                  char *found_path, int path_size);
void find_executable(const char *name, const char *paths, char *found_path, int path_size);
char *set_program_path(char *program_name);

int paths_differ(const char *first, const char *second);
char *derive_output_name(char *input_name, const char *suffix);
char *temporary_output_name(const char *prefix);

#endif
