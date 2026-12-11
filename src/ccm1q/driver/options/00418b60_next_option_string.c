/* 00418b60 next_option_string (READ: the options buffer cursor DAT_004a27a0: its string (none when empty) given, the cursor past its end) */
#include "ccm1q_raw.h"
extern int option_cursor __asm__("DAT_004a27a0");
extern char __cdecl report_fatal_error(char *) __asm__("FUN_004916b0");
extern char str_bad_options_file[] __asm__("s_bad_options_file_004a0000");
extern void *memchr(const void *, int, size_t);
const char *ccm1q_options_end;
int next_option_string(void) __asm__("FUN_00418b60");

/* Consume a string within the options file's tail. O(string length) time, O(1) space. */
int next_option_string(void)
{
  const char *start = (const char *)option_cursor;
  const char *terminator = start && ccm1q_options_end && start < ccm1q_options_end
    ? memchr(start, 0, (size_t)(ccm1q_options_end - start)) : 0;
  if ( !terminator )
  {
    report_fatal_error(str_bad_options_file);
    return 0;
  }
  option_cursor = (int)(terminator + 1);
  return *start ? (int)start : 0;
}
