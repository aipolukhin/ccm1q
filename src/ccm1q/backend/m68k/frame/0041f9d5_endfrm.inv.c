/* Inverse of endfrm (0041f9d5), from its code:
     with a link (or opt_6f): restore_registers(registers_taken), a newline;
     the release r = -frame_size: with a link "\tUNLK\tA6\n" (r 0); else when r and (an
       interrupt, no callee pop, RTD, or not opt_6f): "\tLEA\tr(A7),A7" (r > 8),
       "\tADDQ.L\t#r,A7", or "\tADD.L\t#r,A7" beyond 16 bits (r 0);
     without a link and not opt_6f: restore_registers, a newline;
     opt_6e: "R<name>\n";
     the return: "\tRTE" (an interrupt); a callee pop p: "\tRTD\t#p" when the CPU allows it
       (DAT_004bd3fd bit 0x20) and p fits 15 bits, else "\tMOVE.L\t%(A7),A0" (r still) or
       "\tMOVE.L\t(A7)+,A0", p (+ r + 4) by LEA / ADDQ.L / ADD.L, ".STK 0" (r still),
       "\tJMP\t(A0)"; else "\tRTS"; opt_6e: "E<name>\n".

   inv_endfrm: the inputs of the text printed (needs_frame_link, is_interrupt,
   callee_pop_bytes, the release as frame_size, registers_taken's restored registers);
   the characters read, or -1.  With a link the frame size is not printed (frame_size_known
   0).  opt_6e's lines (the function's name) are not inverted. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char endfrm_unlk[] __asm__("s_UNLK_A6_004a45d8");
extern char endfrm_lea[] __asm__("s_LEA_%s(A7),A7_004a45f4");
extern char endfrm_addq[] __asm__("s_ADDQ.L_#%s,A7_004a45e4");
extern char endfrm_add[] __asm__("s_ADD.L_#%s,A7_004a4604");
extern char endfrm_rte[] __asm__("s_RTE_004a4614");
extern char endfrm_rtd[] __asm__("s_RTD_#%s_004a461c");
extern char endfrm_move_held[] __asm__("s_MOVE.L_%(A7),A0_004a4644");
extern char endfrm_move_pop[] __asm__("s_MOVE.L_(A7)+,A0_004a4658");
extern char endfrm_pop_lea[] __asm__("s_LEA_%s(A7),A7_004a467c");
extern char endfrm_pop_addq[] __asm__("s_ADDQ.L_#%s,A7_004a466c");
extern char endfrm_pop_add[] __asm__("s_ADD.L_#%s,A7_004a468c");
extern char endfrm_stk_0[] __asm__("s_.STK_0_004a469c");
extern char endfrm_jmp[] __asm__("s_JMP_(A0)_004a46a8");
extern char endfrm_rts[] __asm__("s_RTS_004a46b4");
extern char endfrm_cpu __asm__("DAT_004bd3fc+1");
extern char endfrm_opt_6e __asm__("DAT_004be6ae");
extern char endfrm_opt_6f __asm__("DAT_004be6af");

/* LEA / ADDQ.L / ADD.L of a number as the code chooses them: the number, the characters */
static int release_of(const char *text, const char *lea, const char *addq, const char *add, int *value)
{
  int n, low, high;
  inv_fits_signed(16, &low, &high);
  if ( (n = inv_format_number_printed(text, lea, value)) > 0 )
    return *value > 8 && *value <= high ? n : -1;
  if ( (n = inv_format_number_printed(text, addq, value)) > 0 )
    return *value <= 8 && *value >= low ? n : -1;
  if ( (n = inv_format_number_printed(text, add, value)) > 0 )
    return *value < low || *value > high ? n : -1;
  return -1;
}

int inv_endfrm(const char *text, InvFrame *frame)
{
  int i = 0, n, mask = 0, fp = 0, release = 0, low15, high15, value;
  memset(frame, 0, sizeof(*frame));
  if ( endfrm_opt_6e )
    return -1;
  inv_fits_signed(15, &low15, &high15);
  /* with a link: the restore, a newline, UNLK */
  if ( (n = inv_restore_registers(text, &mask, &fp)) >= 0 && text[n] == '\n' && !strncmp(text + n + 1, endfrm_unlk, strlen(endfrm_unlk)) )
    i = n + 1 + (int)strlen(endfrm_unlk), frame->needs_frame_link = 1;
  else
  {
    if ( endfrm_opt_6f )
      return -1;             /* (opt_6f: the restore first, no release before it) */
    /* the release (when the frame has one), then the restore and its newline */
    if ( (n = release_of(text, endfrm_lea, endfrm_addq, endfrm_add, &value)) > 0 )
      i = n, release = value, frame->frame_size = -value;
    if ( (n = inv_restore_registers(text + i, &mask, &fp)) < 0 || text[i + n] != '\n' )
      return -1;
    i += n + 1;
  }
  frame->frame_size_known = !frame->needs_frame_link;
  frame->registers_taken = mask | fp;
  /* the return */
  if ( !strncmp(text + i, endfrm_rte, strlen(endfrm_rte)) )
    return frame->is_interrupt = 1, i + (int)strlen(endfrm_rte);
  if ( !strncmp(text + i, endfrm_rts, strlen(endfrm_rts)) )
    return i + (int)strlen(endfrm_rts);
  if ( (n = inv_format_number_printed(text + i, endfrm_rtd, &value)) > 0 )
  {
    if ( !(endfrm_cpu & 0x20) || !value || value < low15 || value > high15 )
      return -1;
    frame->uses_rtd = 1, frame->callee_pop_bytes = value;
    return i + n;
  }
  {
    /* MOVE.L (A7)+,A0 (the frame released) or MOVE.L %(A7),A0 (not: opt_6f with a pop) */
    int held = 0, k;
    if ( !strncmp(text + i, endfrm_move_pop, strlen(endfrm_move_pop)) )
      i += (int)strlen(endfrm_move_pop);
    else if ( !strncmp(text + i, endfrm_move_held, strlen(endfrm_move_held)) )
      i += (int)strlen(endfrm_move_held), held = 1;
    else
      return -1;
    if ( (n = release_of(text + i, endfrm_pop_lea, endfrm_pop_addq, endfrm_pop_add, &value)) < 0 )
      return -1;
    i += n;
    if ( held )
    {
      if ( strncmp(text + i, endfrm_stk_0, strlen(endfrm_stk_0)) )
        return -1;
      i += (int)strlen(endfrm_stk_0);
      /* (the release not printed: p = value - r - 4, r unknown from this line alone) */
      frame->callee_pop_bytes = value, frame->frame_size_known = 0;
    }
    else
      frame->callee_pop_bytes = value;
    (void)release;
    if ( strncmp(text + i, endfrm_jmp, strlen(endfrm_jmp)) )
      return -1;
    for ( k = 0; k < 1; ++k )
      ;
    return i + (int)strlen(endfrm_jmp);
  }
}
