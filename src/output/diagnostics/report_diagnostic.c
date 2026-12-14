#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_message[SDS_DIAGNOSTIC_MESSAGE_CAPACITY];
extern int native_errno;
extern int enabled_warning_classes;
extern int error_count;
extern int warning_count;
extern int optional_warning_count;
extern int other_diagnostic_count;
extern const char *diagnostic_function_name;
extern char diagnostic_location;
extern int diagnostic_hook_active;
extern int (*source_position_hook)(unsigned int);
extern char str_error[];
extern char str_warning[];
extern char information_kind_text[];
extern char str_other[];
extern char str_internal[];
extern char *alternate_diagnostic_kind_text;
int flush_stdout(void);
char diagnostic_text_hook(char *Str, int);
extern char diagnostic_stream_start[];
int put_stderr_string(const char *text);
extern const char *report_program_name;
extern char diagnostic_program_name_colon[];
extern char diagnostic_location_colon[];
extern char diagnostic_prefix_separator[];
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char warning_class_format[];
extern char diagnostic_kind_separator[];
extern char diagnostic_function_name_separator[];
int put_stderr_char(int Character);
extern char diagnostic_system_error_separator[];
int system_error_text(char *Buffer);
int flush_stderr(void);
extern int (*resync_hook)(unsigned int);
extern void (*fatal_exit_hook)(void);
extern char str_internal_xitfcn[];
_Noreturn void lib_exit(int Code);
extern char suppress_warnings;
extern char suppress_info;
extern int options_warning_mask;
char report_diagnostic(unsigned int flags)
{
  char position_text[512];
  char class_text[12];
  char *kind_text;
  int saved_position;
  int warning_class;
  char *message;

  warning_class = 0;
  message = diagnostic_message;
  saved_position = native_errno;
  if ( diagnostic_message[0] && diagnostic_message[0] < 32 )
  {
    warning_class = diagnostic_message[0];
    ++message;
  }
  /* The diagnostics shift uses CL, including for a signed class byte. */
  unsigned int class_bit = 1u << ((unsigned int)warning_class & 31);
  if ( (flags & SDS_DIAGNOSTIC_KIND_MASK) == SDS_DIAGNOSTIC_KIND_OPTIONAL_WARNING && (class_bit & enabled_warning_classes) != 0 )
    flags = (flags & ~SDS_DIAGNOSTIC_OPTIONAL_WARNING) | SDS_DIAGNOSTIC_ERROR;
  switch ( flags & SDS_DIAGNOSTIC_COUNT_MASK )
  {
    case SDS_DIAGNOSTIC_COUNT_ERROR:
      if ( ++error_count > 30000 )
        --error_count;
      break;
    case SDS_DIAGNOSTIC_COUNT_WARNING:
      ++warning_count;
      break;
    case SDS_DIAGNOSTIC_COUNT_OPTIONAL_WARNING:
      ++optional_warning_count;
      break;
    case SDS_DIAGNOSTIC_COUNT_OTHER:
      ++other_diagnostic_count;
      break;
    default:
      break;
  }
  const unsigned int severity = flags & SDS_DIAGNOSTIC_KIND_MASK;
  if ( severity == SDS_DIAGNOSTIC_KIND_OPTIONAL_WARNING )
  {
    if ( suppress_info )
      return suppress_info;
    if ( class_bit & options_warning_mask )
      return (char)class_bit;
  }

  char status = (char)severity;
  if ( severity == SDS_DIAGNOSTIC_KIND_WARNING )
  {
    status = suppress_warnings;
    if ( status )
      return status;
  }

  diagnostic_function_name = 0;
  diagnostic_location = 0;
  if ( source_position_hook && !diagnostic_hook_active )
  {
    diagnostic_hook_active = 1;
    status = source_position_hook(flags);
    diagnostic_hook_active = 0;
  }
  if ( (flags & SDS_DIAGNOSTIC_SUPPRESS_TEXT) == 0 )
  {
    switch ( flags & SDS_DIAGNOSTIC_KIND_MASK )
    {
      case SDS_DIAGNOSTIC_KIND_ERROR:
        kind_text = str_error;
        break;
      case SDS_DIAGNOSTIC_KIND_WARNING:
        kind_text = str_warning;
        break;
      case SDS_DIAGNOSTIC_KIND_OPTIONAL_WARNING:
        kind_text = information_kind_text;
        break;
      case SDS_DIAGNOSTIC_KIND_OTHER:
        kind_text = str_other;
        break;
      case SDS_DIAGNOSTIC_KIND_INTERNAL:
        kind_text = str_internal;
        break;
      case SDS_DIAGNOSTIC_KIND_ALTERNATE:
        kind_text = (char *)alternate_diagnostic_kind_text;
        break;
      default:
        kind_text = 0;
        break;
    }
    flush_stdout();
    diagnostic_text_hook(diagnostic_stream_start, 0);
    put_stderr_string(report_program_name);
    put_stderr_string(diagnostic_program_name_colon);
    if ( diagnostic_location )
    {
      put_stderr_string(&diagnostic_location);
      put_stderr_string(diagnostic_location_colon);
    }
    put_stderr_string(diagnostic_prefix_separator);
    if ( kind_text )
    {
      put_stderr_string(kind_text);
      if ( warning_class )
      {
        lib_sprintf(class_text, warning_class_format, warning_class);
        put_stderr_string(class_text);
      }
      put_stderr_string(diagnostic_kind_separator);
    }
    if ( diagnostic_function_name )
    {
      put_stderr_string(diagnostic_function_name);
      put_stderr_string(diagnostic_function_name_separator);
    }
    if ( (flags & SDS_DIAGNOSTIC_APPEND_SYSTEM_ERROR) == 0 )
    {
      put_stderr_string(message);
      put_stderr_char(10);
    }
    else
    {
      if ( *message )
      {
        put_stderr_string(message);
        put_stderr_string(diagnostic_system_error_separator);
      }
      native_errno = saved_position;
      system_error_text(position_text);
      put_stderr_string(position_text);
    }
    status = flush_stderr();
  }
  if ( resync_hook && !diagnostic_hook_active )
  {
    diagnostic_hook_active = 1;
    status = resync_hook(flags);
    diagnostic_hook_active = 0;
  }
  if ( (flags & SDS_DIAGNOSTIC_TERMINATE) != 0 )
  {
    if ( fatal_exit_hook )
      fatal_exit_hook();
    put_stderr_string(report_program_name);
    put_stderr_string(str_internal_xitfcn);
    lib_exit(1);
  }
  return status;
}
