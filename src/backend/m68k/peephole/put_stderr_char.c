#include "compiler_abi.h"
extern int (*put_stderr_char_hook)(unsigned int);
extern int lib_fputc(int Character, FILE *Stream);
extern FILE error_output_file;
int put_stderr_char(int Character)
{
  if ( put_stderr_char_hook )
    return put_stderr_char_hook(Character);
  else
    return lib_fputc(Character, &error_output_file);
}
