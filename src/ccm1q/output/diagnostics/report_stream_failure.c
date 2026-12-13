#include "compiler_abi.h"
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char report_stream_failure();

char report_stream_failure()
{
  diagnostic_message = 0;
  return report_diagnostic(0x289u);
}
