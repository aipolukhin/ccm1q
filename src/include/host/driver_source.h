#ifndef CCM1Q_DRIVER_SOURCE_H
#define CCM1Q_DRIVER_SOURCE_H

#include "driver_streams.h"

enum { PRESUMED_SOURCE_LIMIT = 1026, SOURCE_NAME_STORAGE = 1032 };

typedef int (__cdecl *SourcePositionHook)(unsigned int flags);

extern char presumed_file_name[SOURCE_NAME_STORAGE];
extern char source_file_name[SOURCE_NAME_STORAGE];
extern int diagnostic_position;
extern SourcePositionHook source_position_hook;

extern char *__cdecl set_presumed_source(char *name);
extern int __cdecl format_current_position(unsigned int flags);
extern void clear_source_name_hook(void);
extern char *__cdecl begin_source_file(CompilerStream *stream, char *presumed_source, int keyword_mode);
extern int __cdecl note_source_directory(char *source);

#endif
