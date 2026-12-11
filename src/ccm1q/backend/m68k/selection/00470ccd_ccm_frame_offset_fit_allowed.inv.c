/* Inverse of ccm_frame_offset_fit_allowed (00470ccd), from its code: 1 for the modes 16,
   17, 18, 21, 22, and 14, 15 when frame_pointer_mode is 1; 0 for the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char frame_pointer_mode_inverse __asm__("DAT_004bd6a1");

void inv_ccm_frame_offset_fit_allowed(int value, InvValueSet *modes)
{
  static const int with_frame_pointer[] = {14, 15, 16, 17, 18, 21, 22};
  int skip = frame_pointer_mode_inverse == 1 ? 0 : 2;
  modes->except = !value;
  modes->count = 7 - skip;
  memcpy(modes->value, with_frame_pointer + skip, sizeof(int) * (unsigned int)modes->count);
}
