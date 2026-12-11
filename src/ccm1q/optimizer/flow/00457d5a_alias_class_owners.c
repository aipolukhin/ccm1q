/* 00457d5a alias_class_owners (READ: the cached bitmap of the owners aliasing a class) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
extern SdsBitmapChunkCandidate *ccm1q_ref_004b86c8[32] __asm__("DAT_004b86c8");
SdsBitmapChunkCandidate *__cdecl alias_class_owners(unsigned int class_index) __asm__("FUN_00457d5a");

SdsBitmapChunkCandidate *__cdecl alias_class_owners(unsigned int class_index)
{
  SdsSourceScopeOwnerCandidate *i; // [esp+Ch] [ebp-Ch]
  SdsBitmapChunkCandidate *head; // [esp+10h] [ebp-8h]

  if ( !ccm1q_ref_004b86c8[class_index] )
  {
    head = bv_new(membership_set_bits, 0);
    for ( i = scope_owner_list; i; i = i->next_in_source_owner_list_00 )
    {
      if ( i->membership_index_20 != -1 && i->memory_alias_class_28 )
      {
        if ( chkalias(class_index, i->memory_alias_class_28) )
          bv_set(head, i->membership_index_20, 1);
      }
    }
    ccm1q_ref_004b86c8[class_index] = head;
  }
  return ccm1q_ref_004b86c8[class_index];
}
