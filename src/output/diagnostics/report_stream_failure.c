#include "compiler_abi.h"

extern char diagnostic_message;
char report_diagnostic(unsigned int);
char report_stream_failure(void)
{
  diagnostic_message = 0;
  return report_diagnostic(0x289u);
}
