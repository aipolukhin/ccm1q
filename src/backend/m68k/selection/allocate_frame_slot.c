#include "compiler_abi.h"
#include "m68k_selection.h"
#include "type_queries.h"
#include "driver_streams.h"

extern int allocation_size;
extern int stack_alignment;
SdsAction *add_home_frame(int offset, const char *home_name);
extern char home_frames_wanted;
extern int home_frames_off;
int allocate_frame_slot(SdsTypeHeader *slot_type, const char *home_name)
{
  int alignment;
  int alignment_mask;

  allocation_size -= backend_type_size_bytes(slot_type);
  alignment = type_alignment(slot_type);
  if ( stack_alignment < alignment )
    alignment = stack_alignment;
  alignment_mask = alignment - 1;
  while ( (allocation_size & alignment_mask) != 0 )
    --allocation_size;
  if ( home_frames_wanted && asm_output && home_name && !home_frames_off )
    add_home_frame(-allocation_size, home_name);
  return allocation_size;
}
