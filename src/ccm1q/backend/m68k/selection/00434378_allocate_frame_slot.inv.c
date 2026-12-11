/* Inverse of allocate_frame_slot (00434378), from its code: the frame size less the type's
   size (backend_type_size_bytes), then counted down until its bits under the alignment
   mask (min(stack_alignment, type_alignment) - 1) are 0; with DAT_004be700, an output, a
   name and no DAT_004be754 add_home_frame (not in the build: a trap); the frame size
   returned.  So a frame size after F (bits under the mask 0) comes from the sizes before
   in [F + size, G + size - 1], G the next above F with those bits 0 ((F | m) + 1 & ~m).
   The interval, 1, or 0 when F is not one the call leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int stack_alignment_slot __asm__("DAT_004bc810");

int inv_allocate_frame_slot(int frame_after, int size, int alignment, int *before_low, int *before_high)
{
  int a = stack_alignment_slot < alignment ? stack_alignment_slot : alignment;
  unsigned int m = (unsigned int)(a - 1), next;
  if ( (unsigned int)frame_after & m )
    return 0;
  next = (((unsigned int)frame_after | m) + 1) & ~m;
  *before_low = frame_after + size, *before_high = (int)(next - 1) + size;
  return 1;
}

extern char frame_pointer_mode_slot __asm__("DAT_004bd6a1");
/* (the shift of a frame link's offsets: got and want alike but for the number before "(A6)", both negative; 0
   else.  O(the lines' length)) */
static int frame_link_shift(const char *got, const char *want)
{
  const char *g = strstr(got, "(A6)"), *w = strstr(want, "(A6)"), *gt, *gc, *wt, *wc, *gs, *ws;
  char *ge, *we;
  long a, b;
  if ( frame_pointer_mode_slot != 3 || !g || !w || inv_rules_off("frame_link_slot_shift") )
    return 0;
  gt = memrchr(got, '\t', (unsigned int)(g - got)), gc = memrchr(got, ',', (unsigned int)(g - got));
  wt = memrchr(want, '\t', (unsigned int)(w - want)), wc = memrchr(want, ',', (unsigned int)(w - want));
  gs = gc > gt ? gc : gt, ws = wc > wt ? wc : wt;
  if ( !gs || !ws || gs - got != ws - want || memcmp(got, want, (unsigned int)(gs - got + 1)) || strcmp(g, w) )
    return 0;   /* (the operand's start: after the tab or the comma; the same text around the offset) */
  a = strtol(gs + 1, &ge, 0), b = strtol(ws + 1, &we, 0);
  return ge == g && we == w && a < 0 && b < 0 ? (int)(b - a) : 0;
}

/* The generating direction (Phase 12 task 12): a statement's frame allocation read back from its code.  repl_actions
   00404ae0 and opt_freq 00401cb0 restore (registers_taken, allocation_size) from the statement's index record
   (get_ian_asn 00406540) before its code: the frame homes of the variables alloc_reg_scope 00403013 placed for it, which
   a scope's end gives back (the recorded example: pdat and pdat_2 at %-_998-0x10, a later statement's double result
   there too).  The temporaries the code allocates (a helper's result, inst's last gasp, a spill) go down from it, so a
   run of the code from another allocation writes each temporary's offset shifted by the difference, every other text
   alike: got and want (a line of each) differing only in one frame offset (the number after "_998") give that
   difference, else 0.  Under a frame link (frame_pointer_mode 3, dofunc 00445424 at 409 / 766) frame_off 00455426
   builds the frame pointer plus the offset, no frame flag: the offset printed as a number before "(A6)" (frame_link_shift).
   Traced: the original compiler trace analysis/phase12/traces/frame-base-v1.txt; the original compiler trace
   frame_link_shift.c, analysis/phase12/traces/frame-link-shift-v1.txt.  O(the lines' length) */
int inv_allocate_frame_slot_shift(const char *got, const char *want)
{
  const char *g = strstr(got, "_998"), *w = strstr(want, "_998");
  char *ge, *we;
  long a, b;
  if ( !inv_rules_off("allocate_frame_slot_shift") && !g && !w )
    return frame_link_shift(got, want);
  if ( inv_rules_off("allocate_frame_slot_shift") || !g || !w || g - got != w - want || strncmp(got, want, (unsigned int)(g - got)) )
    return 0;
  a = strtol(g + 4, &ge, 0), b = strtol(w + 4, &we, 0);   /* ("%-_998<n>", a double's second half "%-4-_998<n>") */
  if ( ge == g + 4 || we == w + 4 || strcmp(ge, we) || strstr(ge, "_998") )
    return 0;
  return (int)(b - a);
}

/* allocation_size moved by a shift (inv_allocate_frame_slot_shift's): the statement's own start.  O(1) */
extern int allocation_size_slot __asm__("DAT_004bdc20");
void inv_allocate_frame_slot_move(int shift)
{
  allocation_size_slot += shift;
}
