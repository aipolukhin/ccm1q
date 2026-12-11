/* Inverse of source_getc (004197dc), from its code: a pushed-back character (the stack
   DAT_004b71c8, count DAT_004a29c4) taken back; else from the source file (DAT_004b71c0:
   its buffer pointer and count) the bytes read: backslash-newline pairs skipped (each a
   line more, DAT_004a29c8), the character's line (DAT_004a29cc) the line before it; a
   newline the value, a line more, the newline flag (DAT_004a29d0) set; a backslash not
   before a newline the value (the next byte put back, ungetc); another byte the value,
   the flag clear.  (The end of the file and buffer refills (_filbuf) are not followed:
   -1.)  So the state before (pushed count, lines, flag, the buffer pointer and count) is
   a member when the bytes read from it give the value and the state now
   (inv_source_getc_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int pushback_stack_getc[2] __asm__("DAT_004b71c8");
extern int pushed_getc __asm__("DAT_004a29c4");
extern int line_getc __asm__("DAT_004a29c8");
extern int char_line_getc __asm__("DAT_004a29cc");
extern int newline_getc __asm__("DAT_004a29d0");
extern const unsigned int *source_file_getc __asm__("DAT_004b71c0");
int inv_source_getc_member(int value, const InvSourceBefore *before)
{
  const unsigned char *ptr = (const unsigned char *)source_file_getc[0], *at = before->ptr;
  int cnt = (int)source_file_getc[1], lines = 0;
  if ( before->pushed )
    return pushed_getc == before->pushed - 1 && value == pushback_stack_getc[before->pushed - 1] && line_getc == before->line
           && char_line_getc == before->char_line && newline_getc == before->newline && ptr == before->ptr;
  if ( pushed_getc || cnt < 0 || ptr < at || (int)(ptr - at) != before->cnt - cnt )
    return -1;
  while ( ptr - at >= 2 && at[0] == '\\' && at[1] == '\n' )
    at += 2, ++lines;
  if ( char_line_getc != before->line + lines )
    return 0;
  if ( ptr - at == 1 && at[0] == '\n' )
    return value == 10 && line_getc == before->line + lines + 1 && newline_getc == 1;
  if ( ptr - at == 1 && at[0] != '\\' )
    return value == at[0] && line_getc == before->line + lines && newline_getc == 0;
  if ( ptr - at == 1 && at[0] == '\\' && cnt > 0 && ptr[0] != '\n' )
    return value == '\\' && line_getc == before->line + lines && newline_getc == 0;
  return 0;
}
