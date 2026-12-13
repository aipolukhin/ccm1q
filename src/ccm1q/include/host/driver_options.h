#ifndef CCM1Q_DRIVER_OPTIONS_H
#define CCM1Q_DRIVER_OPTIONS_H

enum { ASSEMBLY_HEADER_LINE_LIMIT = 10 };

extern int header_line_count;
extern char *assembly_header_lines[ASSEMBLY_HEADER_LINE_LIMIT];
extern char *option_cursor;
extern const char *option_strings_end;

int dialect_option(void);
char *__cdecl header_line_option(int option, char *line_text);
char *next_option_string(void);
char *__cdecl region_name_option(int option, char *text);
int __cdecl reserve_register_option(int option, char *text);
short __cdecl read_options_file(char *path);

#endif
