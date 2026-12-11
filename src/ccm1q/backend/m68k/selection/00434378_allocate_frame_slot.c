/* 00434378 allocate_frame_slot (READ: allocation_size less the type's size, aligned down to min(stack_alignment, type_alignment)) */
#include "ccm1q_raw.h"
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl backend_type_size_bytes(_BYTE *) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(_BYTE *) __asm__("FUN_00486713");
extern int stack_alignment __asm__("DAT_004bc810");
extern SdsCompilerActionCandidate *__cdecl add_home_frame(int offset, const char *home_name) __asm__("FUN_004098c8");
extern char home_frames_wanted __asm__("DAT_004be700");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int home_frames_off __asm__("DAT_004be754");
int __cdecl allocate_frame_slot(_BYTE *slot_type, char *home_name) __asm__("FUN_00434378");

int __cdecl allocate_frame_slot(_BYTE *slot_type, char *home_name)
{
  int alignment; // [esp+Ch] [ebp-4h]
  int alignment_mask; // [esp+Ch] [ebp-4h]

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
