/* Inverse of lv_solve_loop (00457413), from its code: opt_5b a note ("lv_solve_loop:
   pre-header: %ld" of the block's +0x3c); the solver's filter (DAT_004b8748)
   current_or_listed_86c0 with its block DAT_004b874c the second argument and its record
   DAT_004b86c0 the first, the variable sets solved (lv_solve), each block of the flow
   chain (DAT_004bdba4, by +0x40) the filter takes its statements' sets carried backward
   (live_out_backward); opt_5b: the dump's value (00457b42), else 0.  So the state after
   reads so (the three words before any): 1, or 0 (-1 past the solver's model).  The note's
   text gives the word (inv_lv_solve_loop_note: the format's text before and after its
   %ld, the number between; 1, or 0 when the text is not one). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int (__cdecl *filter_lv_solve_loop)(int) __asm__("DAT_004b8748");
extern unsigned int filter_block_lv_solve_loop __asm__("DAT_004b874c");
extern unsigned int filter_record_lv_solve_loop __asm__("DAT_004b86c0");
extern unsigned int *flow_tail_lv_solve_loop __asm__("DAT_004bdba4");
extern char opt_5b_lv_solve_loop __asm__("DAT_004be69b");
extern char note_format_lv_solve_loop[] __asm__("s_lv_solve_loop:_pre-header:_%ld_004a7cf0");
extern int __cdecl current_or_listed_86c0_loop(int block) __asm__("FUN_004574c5");

int inv_lv_solve_loop(unsigned int record, unsigned int block, int value)
{
  const unsigned int *b;
  int solved;
  if ( filter_lv_solve_loop != current_or_listed_86c0_loop || filter_block_lv_solve_loop != block || filter_record_lv_solve_loop != record
       || (!opt_5b_lv_solve_loop && value) )
    return 0;
  if ( (solved = inv_lv_solve()) != 1 )
    return solved;
  for ( b = flow_tail_lv_solve_loop; b; b = (const unsigned int *)b[16] )
    if ( inv_current_or_listed_86c0_holds(b, 1) == 1 && !inv_live_out_backward(b) )
      return 0;
  return 1;
}

int inv_lv_solve_loop_note(const char *text, long *word)
{
  const char *field = strstr(note_format_lv_solve_loop, "%ld");
  size_t prefix;
  char *end;
  if ( !field || strncmp(text, note_format_lv_solve_loop, prefix = (size_t)(field - note_format_lv_solve_loop)) )
    return 0;
  if ( text[prefix] != '-' && (text[prefix] < '0' || text[prefix] > '9') )
    return 0;
  *word = strtol(text + prefix, &end, 10);
  /* (the digits as %ld writes them: no leading zero, no "-0") */
  if ( (text[prefix] == '-' && (text[prefix + 1] < '1' || text[prefix + 1] > '9')) || (text[prefix] == '0' && end != text + prefix + 1) )
    return 0;
  return !strcmp(end, field + 3);
}
