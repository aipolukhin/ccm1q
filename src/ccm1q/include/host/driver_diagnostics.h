#ifndef CCM1Q_DRIVER_DIAGNOSTICS_H
#define CCM1Q_DRIVER_DIAGNOSTICS_H

extern char __cdecl report_fatal_error(char *message);
extern char __cdecl report_fatal_with_text(char *format, const char *text);
extern char __cdecl report_fatal_with_value(char *format, int value);
extern char __cdecl report_fatal_with_two_values(char *format, int first_value, int second_value);
extern _Noreturn void __cdecl fatal_exit(int status);
extern char too_many_header_lines[];
extern char invalid_options_file[];
extern char too_many_register_options[];
extern char invalid_register_option[];
extern char register_already_busy[];

#endif
