/* 00495700 put_stderr_char (READ: a character to the runtime's stderr (DAT_004b60c0) or its hook) */
#include "ccm1q_raw.h"
extern int (__cdecl *ccm1q_ref_004b5ea4)(_DWORD) __asm__("DAT_004b5ea4");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern FILE error_output_file __asm__("DAT_004b60c0");
int __cdecl put_stderr_char(int Character) __asm__("FUN_00495700");

int __cdecl put_stderr_char(int Character)
{
  if ( ccm1q_ref_004b5ea4 )
    return ccm1q_ref_004b5ea4(Character);
  else
    return lib_fputc(Character, &error_output_file);
}
