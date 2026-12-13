#include "compiler_abi.h"
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern SdsBitmapChunk *__cdecl alias_class_owners(unsigned int class_index);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern unsigned int alias_definition_index_limit;
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void __cdecl statement_owner_masks(SdsSourceStatement *statement, SdsBitmapChunk *first_accumulated_mask, SdsBitmapChunk *second_accumulated_mask);

void __cdecl statement_owner_masks(
        SdsSourceStatement *statement,
        SdsBitmapChunk *first_accumulated_mask,
        SdsBitmapChunk *second_accumulated_mask)
{
  int k;
  int count;
  struct SdsSourceOwnerIndexChunk *j;
  unsigned int bit_index;
  const SdsBitmapChunk *source;
  SdsSourceUseRecord *i;

  if ( statement->live_kill )
  {
    bv_clear(statement->live_kill);
    bv_clear(statement->live_gen);
  }
  else
  {
    statement->live_kill = bv_new(membership_set_bits, 0);
    statement->live_gen = bv_new(membership_set_bits, 0);
  }
  for ( i = statement->first_use; i; i = i->next )
  {
    if ( i->alias_class )
    {
      source = alias_class_owners(i->alias_class);
      bv_or(statement->live_gen, source);
      bv_or(first_accumulated_mask, source);
    }
    else
    {
      bit_index = *((unsigned int *)i->owner_identity + 8);
      if ( bit_index != -1 )
      {
        if ( i->use_count != i->use_then_definition_count )
        {
          bv_set(statement->live_gen, bit_index, 1);
          bv_set(first_accumulated_mask, bit_index, 1);
        }
        if ( i->definition_count )
        {
          for ( j = i->record_indices; j; j = j->next )
          {
            count = j->count;
            for ( k = 0; k < count; ++k )
            {
              if ( *(&j->first_owner_index + k) >= alias_definition_index_limit )
                bv_set(statement->live_kill, bit_index, 1);
            }
          }
        }
      }
    }
  }
  bv_sub(statement->live_kill, statement->live_gen);
  bv_or(second_accumulated_mask, statement->live_kill);
}
