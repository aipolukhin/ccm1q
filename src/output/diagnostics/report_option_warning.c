#include "compiler_abi.h"

extern char keep_output_flag;
extern char __cdecl report_diagnostic(unsigned int flags);
char __cdecl report_option_warning(void);

char __cdecl report_option_warning(void)
{
  return keep_output_flag ? report_diagnostic(0x1bu) : 0;
}
