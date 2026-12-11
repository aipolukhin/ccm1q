/* 00457000 statement_owner_masks (READ: a statement's owner masks from its uses) */
#include "ccm1q_raw.h"
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern SdsBitmapChunkCandidate *__cdecl alias_class_owners(unsigned int class_index) __asm__("FUN_00457d5a");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern unsigned int ccm1q_ref_004bd658 __asm__("DAT_004bd658");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
void __cdecl statement_owner_masks(SdsSourceStatementCandidate *statement, SdsBitmapChunkCandidate *first_accumulated_mask, SdsBitmapChunkCandidate *second_accumulated_mask) __asm__("FUN_00457000");

void __cdecl statement_owner_masks(
        SdsSourceStatementCandidate *statement,
        SdsBitmapChunkCandidate *first_accumulated_mask,
        SdsBitmapChunkCandidate *second_accumulated_mask)
{
  int k; // [esp+Ch] [ebp-20h]
  int count; // [esp+10h] [ebp-1Ch]
  struct SdsSourceOwnerIndexChunkCandidate *j; // [esp+14h] [ebp-18h]
  unsigned int bit_index; // [esp+18h] [ebp-14h]
  const SdsBitmapChunkCandidate *source; // [esp+1Ch] [ebp-10h]
  SdsSourceUseRecordCandidate *i; // [esp+24h] [ebp-8h]

  if ( statement->secondary_mask_3c )
  {
    bv_clear(statement->secondary_mask_3c);
    bv_clear(statement->secondary_mask_38);
  }
  else
  {
    statement->secondary_mask_3c = bv_new(membership_set_bits, 0);
    statement->secondary_mask_38 = bv_new(membership_set_bits, 0);
  }
  for ( i = statement->use_head_1c; i; i = i->next )
  {
    if ( i->polymorphic_0c )
    {
      source = alias_class_owners(i->polymorphic_0c);
      bv_or(statement->secondary_mask_38, source);
      bv_or(first_accumulated_mask, source);
    }
    else
    {
      bit_index = *((_DWORD *)i->owner_identity_10 + 8);
      if ( bit_index != -1 )
      {
        if ( i->routing_flag_20 != i->routing_flag_22 )
        {
          bv_set(statement->secondary_mask_38, bit_index, 1);
          bv_set(first_accumulated_mask, bit_index, 1);
        }
        if ( i->routing_flag_21 )
        {
          for ( j = i->record_indices_1c; j; j = j->next )
          {
            count = j->count;
            for ( k = 0; k < count; ++k )
            {
              if ( *(&j->first_owner_index_08 + k) >= ccm1q_ref_004bd658 )
                bv_set(statement->secondary_mask_3c, bit_index, 1);
            }
          }
        }
      }
    }
  }
  bv_sub(statement->secondary_mask_3c, statement->secondary_mask_38);
  bv_or(second_accumulated_mask, statement->secondary_mask_3c);
}
