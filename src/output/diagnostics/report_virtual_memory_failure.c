#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_message;
extern char str_out_of_memory_compile_again_wit[];
char report_virtual_memory_failure(void)
{
  if (diagnostic_message == '-')
    report_fatal_error(str_out_of_memory_compile_again_wit);
  return report_diagnostic(SDS_DIAGNOSTIC_INTERNAL | SDS_DIAGNOSTIC_TERMINATE);
}
