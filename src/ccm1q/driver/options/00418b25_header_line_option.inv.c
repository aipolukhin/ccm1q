/* Inverse of header_line_option (00418b25), from its code: with fewer than 10 the text
   appended to header_lines (header_line_count one more), else the fatal "too many -a options"
   (the compile stops); the value the text.  So the last header line is the text and the
   value, the count one more than before (inv_header_line_option_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int header_line_count_option __asm__("DAT_004a2760");
extern char *header_lines_option[10] __asm__("DAT_004b7190");
int inv_header_line_option_holds(const char *line_text, int count_before, const char *value)
{
  return count_before < 10 && header_line_count_option == count_before + 1 && header_lines_option[count_before] == line_text && value == line_text;
}
