/* 00418b25 header_line_option (READ: read_options_file option letter a: the text appended to header_lines (at most 10: else the fatal "too many -a options"), written by open_assembly_output after the source records; the value the text. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
extern char str_too_many_a_options[] __asm__("s_too_many_-a_options_004a28f0");
extern int header_line_count __asm__("DAT_004a2760");
extern char *header_lines __asm__("DAT_004b7190");
char *__cdecl header_line_option(int option, char *line_text) __asm__("FUN_00418b25");

char *__cdecl header_line_option(int option, char *line_text)
{
  if ( header_line_count >= 10 )
    report_fatal_error(str_too_many_a_options);
  (&header_lines)[header_line_count++] = line_text;
  return line_text;
}
