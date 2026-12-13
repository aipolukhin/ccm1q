#include "compiler_abi.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char system_error_detail_format[];
extern char *lib_sys_errlist[44];
extern int native_errno;
extern char str_system_error_code[];
extern int lib_sys_nerr;
int system_error_text(char *text_buffer)
{
  if ( lib_sys_nerr > native_errno )
    return lib_sprintf(text_buffer, system_error_detail_format, lib_sys_errlist[native_errno]);
  else
    return lib_sprintf(text_buffer, str_system_error_code, native_errno);
}
