#ifndef CCM1Q_DRIVER_DIAGNOSTICS_H
#define CCM1Q_DRIVER_DIAGNOSTICS_H

enum { SDS_DIAGNOSTIC_MESSAGE_CAPACITY = 512 };

/* A diagnostic combines its printed kind and the counter it updates. */
enum SdsDiagnosticFlags {
    SDS_DIAGNOSTIC_COUNT_MASK = 7,
    SDS_DIAGNOSTIC_COUNT_ERROR = 1,
    SDS_DIAGNOSTIC_COUNT_WARNING = 2,
    SDS_DIAGNOSTIC_COUNT_OPTIONAL_WARNING = 3,
    SDS_DIAGNOSTIC_COUNT_OTHER = 4,
    SDS_DIAGNOSTIC_KIND_MASK = 0x38,
    SDS_DIAGNOSTIC_KIND_ERROR = 0x08,
    SDS_DIAGNOSTIC_KIND_WARNING = 0x10,
    SDS_DIAGNOSTIC_KIND_OPTIONAL_WARNING = 0x18,
    SDS_DIAGNOSTIC_KIND_OTHER = 0x20,
    SDS_DIAGNOSTIC_KIND_INTERNAL = 0x28,
    SDS_DIAGNOSTIC_KIND_ALTERNATE = 0x38,
    SDS_DIAGNOSTIC_SUPPRESS_TEXT = 0x40,
    SDS_DIAGNOSTIC_APPEND_SYSTEM_ERROR = 0x80,
    SDS_DIAGNOSTIC_TERMINATE = 0x200,
    SDS_DIAGNOSTIC_ERROR = SDS_DIAGNOSTIC_KIND_ERROR | SDS_DIAGNOSTIC_COUNT_ERROR,
    SDS_DIAGNOSTIC_WARNING = SDS_DIAGNOSTIC_KIND_WARNING | SDS_DIAGNOSTIC_COUNT_WARNING,
    SDS_DIAGNOSTIC_OPTIONAL_WARNING = SDS_DIAGNOSTIC_KIND_OPTIONAL_WARNING |
                                      SDS_DIAGNOSTIC_COUNT_OPTIONAL_WARNING,
    SDS_DIAGNOSTIC_INTERNAL = SDS_DIAGNOSTIC_KIND_INTERNAL | SDS_DIAGNOSTIC_COUNT_ERROR
};

int warning_enabled(int forced, const char *message);
int warning_class_enabled(const char *message);
char report_diagnostic(unsigned int flags);
struct SdsSymbol;
#ifndef CCM1Q_DATA_SECTION
extern struct SdsSymbol *diagnostic_function_symbol;
#endif

int ccm_pragma_warning(const char *message);
char ccm_raw_template_message(const char *message);
void warn_unreachable_code(void);
void ccm_template_diagnostic(const char *format, const char *text);
char *diagnostic_context_text(int argument_index);
char report_fatal_error(char *message);
char report_error_with_text(const char *format, const char *text);
char report_error_with_two_texts(const char *format, const char *first, const char *second);
char report_error_with_value(const char *format, int value);
char report_warning_with_value(const char *format, int value);
char report_warning_with_values(const char *format, int first, int second);
char report_warning_with_text(const char *format, const char *text);
char report_warning_with_two_texts(const char *format, const char *first, const char *second);
char report_fatal_with_two_texts(const char *format, const char *first, const char *second);
char report_optional_warning_with_two_texts(const char *format, const char *first, const char *second);
char report_single_text_warning(const char *format, const char *text);
char report_warning_message(const char *message);
char report_internal_message(const char *message);
char report_syntax_error(const char *message);
int report_output_open_failure(char *output_name);
char report_stream_failure(void);
char report_fatal_with_text(char *format, const char *text);
char report_fatal_with_value(char *format, int value);
char report_fatal_with_two_values(const char *format, int value, const char *text);
_Noreturn void report_internal_error(const char *message);
_Noreturn void fatal_exit(int status);
extern char too_many_header_lines[];
extern char invalid_options_file[];
extern char too_many_register_options[];
extern char invalid_register_option[];
extern char register_already_busy[];

#endif
