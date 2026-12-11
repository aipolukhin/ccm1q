/* Inverse of format_current_position (00418c6b), from its code: with the position saved
   (position_saved) the saved names and position (saved_name_known, saved_presumed_name,
   saved_source_file_name, diagnostic_position_alternate), else the current ones
   (presumed_name_known, presumed_file_name, source_file_name, diagnostic_position);
   format_source_position of the source file and the presumed name when it is known, else of
   the presumed name alone, with that line and no column; the value its.
   So diagnostic_location read back (format_source_position's inverse) gives those pieces
   (inv_format_current_position_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char position_saved_format __asm__("DAT_004be4d2");
extern char saved_name_known_format __asm__("DAT_004bdcb4");
extern char saved_presumed_name_format[1026] __asm__("DAT_004be0d0");
extern char saved_source_file_name_format[1040] __asm__("DAT_004bdcc0");
extern int diagnostic_position_alternate_format __asm__("DAT_004bdcb0");
extern char presumed_name_known_format __asm__("DAT_004bdcb5");
extern char presumed_file_name_format __asm__("DAT_004a2e30");
extern char source_file_name_format[1032] __asm__("DAT_004a3238");
extern int diagnostic_position_format __asm__("DAT_004bdcac");
extern char diagnostic_location_current[] __asm__("DAT_004be8a0");
int inv_format_current_position_holds(int value)
{
  const char *file, *function, *first, *second;
  int known, line;
  InvSourcePosition got;
  if ( position_saved_format )
    known = saved_name_known_format, function = saved_presumed_name_format, file = saved_source_file_name_format, line = diagnostic_position_alternate_format;
  else
    known = presumed_name_known_format, function = &presumed_file_name_format, file = source_file_name_format, line = diagnostic_position_format;
  first = known ? file : function, second = known ? function : 0;
  return inv_format_source_position(diagnostic_location_current, value, &got) && got.has_file && got.file_length == (int)strlen(first)
         && !strncmp(got.file, first, (unsigned int)got.file_length) && got.has_function == (second != 0)
         && (!second || (got.function_length == (int)strlen(second) && !strncmp(got.function, second, (unsigned int)got.function_length))) && got.line == line;
}
