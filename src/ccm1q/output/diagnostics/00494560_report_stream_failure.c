/* 00494560 report_stream_failure (READ: a fatal I/O error without a text: diagnostic_message emptied, report_diagnostic(0x289) (the system error text of lib_errno; the compile stops): check_output_stream (the stream's error flag 0x20), stream_close_checked, flush_stream, stream_seek_checked (their failure), malloc_or_fatal (no memory); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char report_stream_failure() __asm__("FUN_00494560");

char report_stream_failure()
{
  diagnostic_message = 0;
  return report_diagnostic(0x289u);
}
