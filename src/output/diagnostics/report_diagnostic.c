#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_message;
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
  message = &diagnostic_message;
  saved_position = native_errno;
  if ( diagnostic_message && diagnostic_message < 32 )
  {
    warning_class = diagnostic_message;
    ++message;
  }
  /* The diagnostics shift uses CL, including for a signed class byte. */
  unsigned int class_bit = 1u << ((unsigned int)warning_class & 31);
  if ( (flags & 0x38) == 0x18 && (class_bit & enabled_warning_classes) != 0 )
    flags = flags & 0xFFFFFFE4 | 9;
  switch ( flags & 7 )
  {
    case 1u:
      if ( ++error_count > 30000 )
        --error_count;
      break;
    case 2u:
      ++warning_count;
      break;
    case 3u:
      ++optional_warning_count;
      break;
    case 4u:
      ++other_diagnostic_count;
      break;
    default:
      break;
  }
  const unsigned int severity = flags & 0x38;
  if ( severity == 0x18 )
  {
    if ( suppress_info )
      return suppress_info;
    if ( class_bit & options_warning_mask )
      return (char)class_bit;
  }

  char status = (char)severity;
  if ( severity == 0x10 )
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
  if ( (flags & 0x40) == 0 )
  {
    switch ( flags & 0x38 )
    {
      case 8u:
        kind_text = str_error;
        break;
      case 0x10u:
        kind_text = str_warning;
        break;
      case 0x18u:
        kind_text = information_kind_text;
        break;
      case 0x20u:
        kind_text = str_other;
        break;
      case 0x28u:
        kind_text = str_internal;
        break;
      case 0x38u:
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
    if ( (flags & 0x80u) == 0 )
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
  if ( (flags & 0x200) != 0 )
  {
    if ( fatal_exit_hook )
      fatal_exit_hook();
    put_stderr_string(report_program_name);
    put_stderr_string(str_internal_xitfcn);
    lib_exit(1);
  }
  return status;
}
