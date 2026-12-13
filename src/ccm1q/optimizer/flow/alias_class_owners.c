#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern SdsSourceScopeOwner *scope_owner_list;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern int __cdecl chkalias(int, int);
extern SdsBitmapChunk *alias_class_owner_sets[32];
SdsBitmapChunk *__cdecl alias_class_owners(unsigned int class_index);

SdsBitmapChunk *__cdecl alias_class_owners(unsigned int class_index)
{
  SdsSourceScopeOwner *i;
  SdsBitmapChunk *head;

  if ( !alias_class_owner_sets[class_index] )
  {
    head = bv_new(membership_set_bits, 0);
    for ( i = scope_owner_list; i; i = i->next_in_source_owner_list )
    {
      if ( i->membership_index != -1 && i->memory_alias_class )
      {
        if ( chkalias(class_index, i->memory_alias_class) )
          bv_set(head, i->membership_index, 1);
      }
    }
    alias_class_owner_sets[class_index] = head;
  }
  return alias_class_owner_sets[class_index];
}
