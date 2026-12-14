#ifndef CCM1Q_DRIVER_DIAGNOSTICS_H
#define CCM1Q_DRIVER_DIAGNOSTICS_H

int warning_enabled(int forced, const char *message);
int warning_class_enabled(const char *message);
char report_diagnostic(unsigned int flags);
struct SdsSymbol;
#ifndef CCM1Q_DATA_SECTION
extern struct SdsSymbol *diagnostic_function_symbol;
#endif

int ccm_pragma_warning(const char *message);
char ccm_raw_template_message(const char *message);
void ccm_template_diagnostic(const char *format, const char *text);
char *diagnostic_context_text(int argument_index);
char report_fatal_error(char *message);
char report_error_with_text(const char *format, int text);
char report_error_with_two_texts(const char *format, int first, int second);
char report_error_with_value(const char *format, int value);
char report_warning_with_value(const char *format, int value);
char report_warning_with_values(const char *format, int first, int second);
char report_warning_with_text(const char *format, int text);
char report_warning_with_two_texts(const char *format, int first, int second);
char report_fatal_with_two_texts(const char *format, int first, int second);
char report_format2_0x1b(const char *format, int first, int second);
char report_format_0x12(const char *format, int argument);
char report_message_0x12(const char *message);
char report_message_0x29(const char *message);
char report_syntax_error(const char *message);
int report_output_open_failure(char *output_name);
char report_stream_failure(void);
char report_fatal_with_text(char *format, const char *text);
char report_fatal_with_value(char *format, int value);
char report_fatal_with_two_values(char *format, int first_value, int second_value);
_Noreturn void report_internal_error(const char *message);
_Noreturn void fatal_exit(int status);
extern char too_many_header_lines[];
extern char invalid_options_file[];
extern char too_many_register_options[];
extern char invalid_register_option[];
extern char register_already_busy[];

#endif
