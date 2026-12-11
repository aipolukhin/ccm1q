/* Inverse of restore_registers (0041f7ad), from its code: for a nonzero mask, the FP
   registers of registers_taken (FMOVEM.X (A7)+,<list>: first unless opt_6f, else last)
   and the mask's D/A registers (MOVEM.L\t(A7)+,<list>), each with a newline; a single
   register's line rewrites the mnemonic's last 'M' as in save_registers.  opt_6d's
   stack check line is not inverted.

   inv_restore_registers: the mask's D/A bits and registers_taken's FP bits (16..23) of
   the text printed; the characters read (a prefix), or -1 when it is not its spelling. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char restore_fmovem_first[] __asm__("s_FMOVEM.X_(A7)+,_004a45a0");
extern char restore_movem[] __asm__("s_MOVEM.L_(A7)+,_004a45b4");
extern char restore_fmovem_last[] __asm__("s_FMOVEM.X_(A7)+,_004a45c4");
extern char restore_opt_6d __asm__("DAT_004be6ad");
extern char restore_opt_6f __asm__("DAT_004be6af");

int inv_restore_registers(const char *text, int *mask, int *fp_taken)
{
  static char mnemonic[64];
  const char *list;
  int i = 0, n;
  *mask = 0, *fp_taken = 0;
  if ( restore_opt_6d )
    return -1;
  /* (the strings hold the mnemonic and "(A7)+,": the list follows) */
  if ( !restore_opt_6f && (list = strchr(restore_fmovem_first, '(')) )
  {
    memcpy(mnemonic, restore_fmovem_first, list - restore_fmovem_first), mnemonic[list - restore_fmovem_first] = 0;
    if ( (n = inv_save_registers_list_line(text, mnemonic, 'X', list, 16, 23, "\n", fp_taken)) > 0 )
      i += n;
  }
  if ( (list = strchr(restore_movem, '(')) )
  {
    memcpy(mnemonic, restore_movem, list - restore_movem), mnemonic[list - restore_movem] = 0;
    if ( (n = inv_save_registers_list_line(text + i, mnemonic, 'L', list, 0, 14, "\n", mask)) > 0 )
      i += n;
  }
  if ( restore_opt_6f && (list = strchr(restore_fmovem_last, '(')) )
  {
    memcpy(mnemonic, restore_fmovem_last, list - restore_fmovem_last), mnemonic[list - restore_fmovem_last] = 0;
    if ( (n = inv_save_registers_list_line(text + i, mnemonic, 'X', list, 16, 23, "\n", fp_taken)) > 0 )
      i += n;
  }
  return i;                  /* (what follows is the caller's) */
}
