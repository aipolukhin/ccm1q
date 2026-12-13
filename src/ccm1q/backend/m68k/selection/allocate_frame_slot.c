#include "compiler_abi.h"
extern int allocation_size;
extern int __cdecl backend_type_size_bytes(unsigned char *);
extern int __cdecl type_alignment(unsigned char *);
extern int stack_alignment;
extern SdsAction *__cdecl add_home_frame(int offset, const char *home_name);
extern char home_frames_wanted;
extern FILE *asm_output;
extern int home_frames_off;
int __cdecl allocate_frame_slot(unsigned char *slot_type, char *home_name);

int __cdecl allocate_frame_slot(unsigned char *slot_type, char *home_name)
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
