#include "compiler_abi.h"
extern char diagnostic_message;
extern char str_out_of_memory_compile_again_wit[];
extern char __cdecl report_fatal_error(char *);
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl report_virtual_memory_failure(void);

char __cdecl report_virtual_memory_failure(void)
{
  if (diagnostic_message == '-')
    report_fatal_error(str_out_of_memory_compile_again_wit);
  return report_diagnostic(0x229u);
}
