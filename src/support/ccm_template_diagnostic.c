#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message[SDS_DIAGNOSTIC_MESSAGE_CAPACITY];
void ccm_template_diagnostic(const char *format, const char *text)
{
  lib_sprintf(diagnostic_message, format, text);
  report_diagnostic(SDS_DIAGNOSTIC_INTERNAL | SDS_DIAGNOSTIC_TERMINATE);
}
