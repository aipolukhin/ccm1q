/* Inverse of begin_frame (0041f55c), from its code:
     with a frame link: "\tLINK" [".L" when the frame does not fit 16 bits, the CPU
       allowing it (DAT_004bd3ff bit 0x10), a warning] "\tA6,#" format_number(frame_size)
       newline: the frame allocated; or (no long LINK) "\tMOVE.L\tA6,-(A7)\n\tMOVE.L\tA7,A6\n";
     without one (and not opt_6f): save_registers(registers_taken), then "_998\t=\t%\n"
       when ccm_adjusted_negative_constant (cleared);
     unless allocated, a nonzero frame: n = -frame_size by format_number, "\tLEA\t-n(A7),A7"
       (n > 8), "\tSUBQ.L\t#n,A7", or "\tSUB.L\t#n,A7" beyond 16 bits (a warning);
     with a link (or opt_6f): save_registers(registers_taken);
     "_999\t=\t%..." when DAT_004bd6b8.

   inv_begin_frame: the inputs of the text printed (needs_frame_link, frame_size, the saved
   registers, which form, the flags); the characters read, or -1 when the text is not
   begin_frame's.  Parts by their callees' inverses (inv_format_number, inv_save_registers,
   inv_format_number_printed over the formats as the C library prints them). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char frame_link[] __asm__("s_LINK_004a44fc");
extern char frame_link_long[] __asm__("DAT_004a4504");
extern char frame_link_a6[] __asm__("s_A6,#_004a4508");
extern char frame_link_moves[] __asm__("s_MOVE.L_A6,-(A7)_MOVE.L_A7,A6_004a4510");
extern char frame_998[] __asm__("s__998_=_%%_004a4530");
extern char frame_lea[] __asm__("s_LEA_-%s(A7),A7_004a454c");
extern char frame_subq[] __asm__("s_SUBQ.L_#%s,A7_004a453c");
extern char frame_sub[] __asm__("s_SUB.L_#%s,A7_004a4560");
extern char frame_999[] __asm__("s__999_=_%%_004a4570");
extern char frame_opt_6f __asm__("DAT_004be6af");

int inv_begin_frame(const char *text, InvFrame *frame)
{
  int i = 0, n, low, high, allocated = 0, value;
  memset(frame, 0, sizeof(*frame));
  inv_fits_signed(16, &low, &high);
  if ( !strncmp(text, frame_link, strlen(frame_link)) )
  {
    i = (int)strlen(frame_link), frame->needs_frame_link = 1;
    if ( !strncmp(text + i, frame_link_long, strlen(frame_link_long)) )
      i += (int)strlen(frame_link_long), frame->link_form = 1;
    if ( strncmp(text + i, frame_link_a6, strlen(frame_link_a6)) )
      return -1;
    i += (int)strlen(frame_link_a6);
    if ( (n = inv_format_number(text + i, &frame->frame_size)) < 0 || text[i + n] != '\n' )
      return -1;
    i += n + 1, allocated = 1;
    /* (the long form exactly for a frame beyond 16 bits) */
    if ( (frame->frame_size < low || frame->frame_size > high) != (frame->link_form == 1) )
      return -1;
  }
  else if ( !strncmp(text, frame_link_moves, strlen(frame_link_moves)) )
    i = (int)strlen(frame_link_moves), frame->needs_frame_link = 1, frame->link_form = 2;
  else if ( !frame_opt_6f )
  {
    if ( (n = inv_save_registers(text, &frame->registers_taken)) < 0 )
      return -1;
    i = n;
    if ( (n = inv_format_number_printed_text(text + i, frame_998)) > 0 )
      i += n, frame->adjusted_negative = 1;
  }
  if ( !allocated && (n = inv_format_number_printed(text + i, frame_lea, &value)) > 0 )
  {
    /* LEA -n(A7),A7: n printed signed above 8 within 16 bits */
    if ( value <= 8 || value > high )
      return -1;
    i += n, frame->frame_size = -value;
  }
  else if ( !allocated && (n = inv_format_number_printed(text + i, frame_subq, &value)) > 0 )
  {
    if ( value > 8 || value < low || !value )
      return -1;
    i += n, frame->frame_size = -value;
  }
  else if ( !allocated && (n = inv_format_number_printed(text + i, frame_sub, &value)) > 0 )
  {
    if ( value >= low && value <= high )
      return -1;
    i += n, frame->frame_size = -value;
  }
  if ( frame->needs_frame_link || frame_opt_6f )
  {
    if ( (n = inv_save_registers(text + i, &frame->registers_taken)) < 0 )
      return -1;
    i += n;
  }
  if ( (n = inv_format_number_printed_text(text + i, frame_999)) > 0 )
    i += n, frame->symbol_999 = 1;
  return i;
}
