/* 004086f9 add_listing_line (READ: action kind 9 (source line comment)) */
#include "ccm1q_raw.h"
extern int current_block __asm__("DAT_004bd66c");
extern int last_listing_line_number __asm__("DAT_004b70bc");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int last_action_kind __asm__("DAT_004b70b8");
SdsCompilerActionCandidate *__cdecl add_listing_line(unsigned int line_number) __asm__("FUN_004086f9");

SdsCompilerActionCandidate *__cdecl add_listing_line(unsigned int line_number)
{
  if ( last_action_kind == 9 )
  {
    if ( line_number > last_listing_line_number )
    {
      SdsCompilerActionCandidate *tail_action = *(SdsCompilerActionCandidate **)(current_block + 20);
      tail_action->previous->polymorphic_payload_18 = line_number;
      last_listing_line_number = line_number;
    }
    /* PE 0040877f reads an unwritten local on this path. All three
       callers of listing_source_line discard the forwarded value. */
    return nullptr;
  }

  SdsCompilerActionCandidate *listing_action;
  alloc_action(&listing_action);
  listing_action->kind_15 = 9;
  listing_action->polymorphic_payload_18 = line_number;
  insert_action_before_tail((_DWORD *)current_block, (int)listing_action, 0);
  last_listing_line_number = line_number;
  return listing_action;
}
