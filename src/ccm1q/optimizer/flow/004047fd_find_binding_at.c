/* 004047fd find_binding_at (READ: the owner's first binding whose bitmap has the position) */
#include "ccm1q_raw.h"
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");

SdsSourceBindingCandidate *__cdecl find_binding_at(
        SdsSourceScopeOwnerCandidate *owner,
        unsigned int bitmap_position,
        int list_selector)
{
  struct SdsSourceBindingCandidate *first_binding_58; // [esp+14h] [ebp-4h]

  if ( list_selector )
    first_binding_58 = owner->first_binding_58;
  else
    first_binding_58 = owner->second_binding_5c;
  if ( bitmap_position != -1 )
  {
    while ( first_binding_58 )
    {
      if ( !first_binding_58->statement_index_bitmap_2c
        || bv_test(&first_binding_58->statement_index_bitmap_2c->next, bitmap_position) )
      {
        break;
      }
      first_binding_58 = first_binding_58->next_in_owner_list_candidate;
    }
  }
  return first_binding_58;
}
