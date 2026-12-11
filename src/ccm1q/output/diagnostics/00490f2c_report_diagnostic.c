/* 00490f2c report_diagnostic (READ: counts errors/warnings by flags & 7, prints position, kind (error/warning/other/internal), class and message to stderr; flag 0x200 exits) */
#include "ccm1q_raw.h"
extern char diagnostic_message __asm__("DAT_004beaa0");
extern int lib_errno __asm__("DAT_004b6530");
extern int enabled_warning_classes __asm__("DAT_004b58c0");
extern int error_count __asm__("DAT_004b58c4");
extern int ccm1q_ref_004b58c8 __asm__("DAT_004b58c8");
extern int ccm1q_ref_004b58cc __asm__("DAT_004b58cc");
extern int ccm1q_ref_004b58d0 __asm__("DAT_004b58d0");
extern int ccm1q_ref_004b58dc __asm__("DAT_004b58dc");
extern char diagnostic_location __asm__("DAT_004be8a0");
extern int diagnostic_hook_active __asm__("DAT_004b58f0");
extern int (__cdecl *source_position_hook)(_DWORD) __asm__("DAT_004b58e0");
extern char str_error[] __asm__("s_error_004b5900");
extern char str_warning[] __asm__("s_warning_004b5908");
extern char ccm1q_ref_004b5910[] __asm__("DAT_004b5910");
extern char str_other[] __asm__("s_other_004b5918");
extern char str_internal[] __asm__("s_internal_004b5920");
extern _UNKNOWN *ccm1q_ref_004b58ec __asm__("PTR_DAT_004b58ec");
extern int flush_stdout() __asm__("FUN_004952c8");
extern char __cdecl diagnostic_text_hook(char *Str, int a2) __asm__("FUN_00490371");
extern char ccm1q_ref_004b592c[] __asm__("DAT_004b592c");
extern int __cdecl put_stderr_string(char *) __asm__("FUN_0049573f");
extern const char *report_program_name __asm__("PTR_DAT_004b58d4");
extern char ccm1q_ref_004b5930[] __asm__("DAT_004b5930");
extern char ccm1q_ref_004b5934[] __asm__("DAT_004b5934");
extern char ccm1q_ref_004b5938[] __asm__("DAT_004b5938");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char ccm1q_ref_004b593c[] __asm__("DAT_004b593c");
extern char ccm1q_ref_004b5944[] __asm__("DAT_004b5944");
extern char ccm1q_ref_004b5948[] __asm__("DAT_004b5948");
extern int __cdecl put_stderr_char(int Character) __asm__("FUN_00495700");
extern char ccm1q_ref_004b594c[] __asm__("DAT_004b594c");
extern int __cdecl system_error_text(char *Buffer) __asm__("FUN_004957b0");
extern int flush_stderr() __asm__("FUN_00495778");
extern int (__cdecl *resync_hook)(_DWORD) __asm__("DAT_004b58e4");
extern void (__cdecl *fatal_exit_hook)(void) __asm__("DAT_004b58e8");
extern char str_internal_xitfcn[] __asm__("s_:_internal:_xitfcn_004b5950");
extern void __cdecl __noreturn ccm1q_ref_004977b0(int Code) __asm__("FUN_004977b0");
extern char opt_14_copy __asm__("DAT_004b58b4");
extern char opt_15_copy __asm__("DAT_004b58b8");
extern int options_warning_mask __asm__("DAT_004b58bc");
char __cdecl report_diagnostic(unsigned int flags) __asm__("FUN_00490f2c");

char __cdecl report_diagnostic(unsigned int flags)
{
  char position_text[512]; // [esp+14h] [ebp-21Ch] BYREF
  char class_text[12]; // [esp+214h] [ebp-1Ch] BYREF
  char *kind_text; // [esp+220h] [ebp-10h]
  int saved_position; // [esp+224h] [ebp-Ch]
  int warning_class; // [esp+228h] [ebp-8h]
  char *message; // [esp+22Ch] [ebp-4h]

  warning_class = 0;
  message = &diagnostic_message;
  saved_position = lib_errno;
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
      ++ccm1q_ref_004b58c8;
      break;
    case 3u:
      ++ccm1q_ref_004b58cc;
      break;
    case 4u:
      ++ccm1q_ref_004b58d0;
      break;
    default:
      break;
  }
  const unsigned int severity = flags & 0x38;
  if ( severity == 0x18 )
  {
    if ( opt_15_copy )
      return opt_15_copy;
    if ( class_bit & options_warning_mask )
      return (char)class_bit;
  }

  char status = (char)severity;
  if ( severity == 0x10 )
  {
    status = opt_14_copy;
    if ( status )
      return status;
  }

  ccm1q_ref_004b58dc = 0;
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
        kind_text = ccm1q_ref_004b5910;
        break;
      case 0x20u:
        kind_text = str_other;
        break;
      case 0x28u:
        kind_text = str_internal;
        break;
      case 0x38u:
        kind_text = (char *)ccm1q_ref_004b58ec;
        break;
      default:
        kind_text = nullptr;
        break;
    }
    flush_stdout();
    diagnostic_text_hook(ccm1q_ref_004b592c, 0);
    put_stderr_string(report_program_name);
    put_stderr_string(ccm1q_ref_004b5930);
    if ( diagnostic_location )
    {
      put_stderr_string(&diagnostic_location);
      put_stderr_string(ccm1q_ref_004b5934);
    }
    put_stderr_string(ccm1q_ref_004b5938);
    if ( kind_text )
    {
      put_stderr_string(kind_text);
      if ( warning_class )
      {
        lib_sprintf(class_text, ccm1q_ref_004b593c, warning_class);
        put_stderr_string(class_text);
      }
      put_stderr_string(ccm1q_ref_004b5944);
    }
    if ( ccm1q_ref_004b58dc )
    {
      put_stderr_string((char *)ccm1q_ref_004b58dc);
      put_stderr_string(ccm1q_ref_004b5948);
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
        put_stderr_string(ccm1q_ref_004b594c);
      }
      lib_errno = saved_position;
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
    ccm1q_ref_004977b0(1);
  }
  return status;
}
