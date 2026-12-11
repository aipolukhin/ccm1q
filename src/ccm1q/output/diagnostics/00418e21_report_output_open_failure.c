/* 00418e21 report_output_open_failure (READ: open_assembly_output when the output file does not open: error_count 128, report_io_fatal of the name; the value 0. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int error_count __asm__("DAT_004b58c4");
extern char __cdecl report_io_fatal(char *Source) __asm__("FUN_00492880");
int __cdecl report_output_open_failure(char *output_name) __asm__("FUN_00418e21");

int __cdecl report_output_open_failure(char *output_name)
{
  error_count = 128;
  report_io_fatal(output_name);
  return 0;
}
