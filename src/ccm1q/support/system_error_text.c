#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char ccm1q_ref_text_s_14[];
extern char *lib_sys_errlist[44];
extern int lib_errno;
extern char str_system_error_code[];
extern int lib_sys_nerr;
int __cdecl system_error_text(char *text_buffer);

int __cdecl system_error_text(char *text_buffer)
{
  if ( lib_sys_nerr > lib_errno )
    return lib_sprintf(text_buffer, ccm1q_ref_text_s_14, lib_sys_errlist[lib_errno]);
  else
    return lib_sprintf(text_buffer, str_system_error_code, lib_errno);
}
