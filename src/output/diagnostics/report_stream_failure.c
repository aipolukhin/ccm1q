#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_message;
char report_stream_failure(void)
{
  diagnostic_message = 0;
  return report_diagnostic(0x289u);
}
