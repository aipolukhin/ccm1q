/* Inverse of save_registers (0041f21d), from its code: for a nonzero mask, the FP
   registers' line (FMOVEM.X: first with opt_6f, else last) and the D/A registers' line
   (MOVEM.L), each "<mnemonic><list>,-(A7)\n" (format_register_list); a single register
   rewrites the mnemonic's last 'M' and what follows to ".L " / ".X " (MOVE.L, FMOVE.X).
   opt_6d's stack check lines (the function's name) are not inverted.

   inv_save_registers: the mask of the text printed (its D/A bits 0..14, FP bits 16..23),
   the characters read (a prefix of the text), or -1 when it is not save_registers' spelling. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char save_fmovem_first[] __asm__("s_FMOVEM.X_004a4498");
extern char save_tail_first[] __asm__("s_,-(A7)_004a44a4");
extern char save_movem[] __asm__("s_MOVEM.L_004a44ac");
extern char save_tail[] __asm__("s_,-(A7)_004a44b8");
extern char save_fmovem_last[] __asm__("s_FMOVEM.X_004a44c0");
extern char save_tail_last[] __asm__("s_,-(A7)_004a44cc");
extern char save_opt_6d __asm__("DAT_004be6ad");
extern char save_opt_6f __asm__("DAT_004be6af");
char *strrchr(const char *s, int c);

/* one register line from text: its mnemonic (or the single register's spelling: its last
   'M' and what follows rewritten '.', letter, ' '), the list of [first, last], the tail;
   the characters read, or -1 */
int inv_save_registers_list_line(const char *text, const char *mnemonic, int letter, const char *before, int first, int last, const char *tail, int *mask)
{
  static char one[64];
  int m = (int)strlen(mnemonic), b = (int)strlen(before), t = (int)strlen(tail), n, count = 0, many;
  char *at;
  /* the single register's spelling, as the code makes it */
  memcpy(one, mnemonic, m + 1);
  if ( (at = strrchr(one, 'M')) )
    at[0] = '.', at[1] = (char)letter, at[2] = ' ';
  if ( !strncmp(text, mnemonic, m) )
    many = 1;
  else if ( !strncmp(text, one, m) )
    many = 0;
  else
    return -1;
  if ( strncmp(text + m, before, b) || (n = inv_format_register_list(text + m + b, first, last, mask, &count)) < 0 || (count > 1) != many
       || strncmp(text + m + b + n, tail, t) )
    return -1;
  return m + b + n + t;
}

int inv_save_registers(const char *text, int *mask)
{
  int i = 0, n;
  *mask = 0;
  if ( save_opt_6d )
    return -1;
  if ( save_opt_6f && (n = inv_save_registers_list_line(text, save_fmovem_first, 'X', "", 16, 23, save_tail_first, mask)) > 0 )
    i += n;
  if ( (n = inv_save_registers_list_line(text + i, save_movem, 'L', "", 0, 14, save_tail, mask)) > 0 )
    i += n;
  if ( !save_opt_6f && (n = inv_save_registers_list_line(text + i, save_fmovem_last, 'X', "", 16, 23, save_tail_last, mask)) > 0 )
    i += n;
  return i;                  /* (what follows is the caller's) */
}
