/* Format an error, warning or fatal message before emitting it. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_message[SDS_DIAGNOSTIC_MESSAGE_CAPACITY];
int lib_sprintf(char *buffer, const char *format, ...);

char report_error_with_text(const char *format, const char *reported_text)
{
  lib_sprintf(diagnostic_message, format, reported_text);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR);
}

char report_error_with_two_texts(const char *format, const char *first_text, const char *second_text)
{
  lib_sprintf(diagnostic_message, format, first_text, second_text);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR);
}

char report_warning_with_text(const char *format, const char *text)
{
  lib_sprintf(diagnostic_message, format, text);
  return report_diagnostic(SDS_DIAGNOSTIC_OPTIONAL_WARNING);
}

char report_warning_with_two_texts(const char *format, const char *first_text, const char *second_text)
{
  lib_sprintf(diagnostic_message, format, first_text, second_text);
  return report_diagnostic(SDS_DIAGNOSTIC_WARNING);
}

char report_error_with_value(const char *format, int reported_value)
{
  lib_sprintf(diagnostic_message, format, reported_value);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR);
}

char report_warning_with_value(const char *format, int reported_value)
{
  lib_sprintf(diagnostic_message, format, reported_value);
  return report_diagnostic(SDS_DIAGNOSTIC_WARNING);
}

char report_warning_with_values(const char *format, int first_value, int second_value)
{
  lib_sprintf(diagnostic_message, format, first_value, second_value);
  return report_diagnostic(SDS_DIAGNOSTIC_OPTIONAL_WARNING);
}

char report_fatal_with_value(char *format, int reported_value)
{
  lib_sprintf(diagnostic_message, format, reported_value);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR | SDS_DIAGNOSTIC_TERMINATE);
}

char report_fatal_with_two_values(const char *format, int value, const char *text)
{
  lib_sprintf(diagnostic_message, format, value, text);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR | SDS_DIAGNOSTIC_TERMINATE);
}

char report_fatal_with_two_texts(const char *format, const char *first_text, const char *second_text)
{
  lib_sprintf(diagnostic_message, format, first_text, second_text);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR | SDS_DIAGNOSTIC_TERMINATE);
}
