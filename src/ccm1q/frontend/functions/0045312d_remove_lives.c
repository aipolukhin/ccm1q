/* 0045312d remove_lives (BINARY_TAG: string remove_lives) */
#include "ccm1q_raw.h"
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
extern BOOL __cdecl home_unused_by_sources(int, int, SdsSourceScopeOwnerCandidate *owner, int, int) __asm__("FUN_00453491");
extern SdsSourceBindingCandidate *__cdecl common_binding_of_sources(int, int, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452c5f");
extern _DWORD *__cdecl remove_life(_DWORD *, _DWORD *) __asm__("FUN_00452bc2");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_remove_lives[] __asm__("s_remove_lives_004a7b40");
extern int __cdecl bv_is_sub_null(_DWORD *, _DWORD *) __asm__("FUN_00411119");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
SdsSourceScopeOwnerCandidate *remove_lives() __asm__("FUN_0045312d");

SdsSourceScopeOwnerCandidate *remove_lives()
{
  SdsSourceScopeOwnerCandidate *result; // eax
  unsigned int head_word; // [esp+10h] [ebp-3Ch]
  SdsBitmapChunkCandidate *union_bitmap; // [esp+14h] [ebp-38h]
  struct SdsSourceBindingCandidate *binding; // [esp+18h] [ebp-34h]
  int life_count; // [esp+1Ch] [ebp-30h]
  _DWORD *second_cell; // [esp+20h] [ebp-2Ch]
  int *first_cell; // [esp+24h] [ebp-28h]
  SdsEventHandleRecordCandidate *home_handle; // [esp+2Ch] [ebp-20h]
  SdsEventHandleRecordCandidate *shared_handle; // [esp+34h] [ebp-18h]
  int *next_cell; // [esp+3Ch] [ebp-10h]
  int *cell; // [esp+40h] [ebp-Ch]
  _DWORD *life_list; // [esp+44h] [ebp-8h]
  SdsSourceScopeOwnerCandidate *scope_owner; // [esp+48h] [ebp-4h]

  result = scope_owner_list;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list_00 )
  {
    if ( scope_owner->membership_index_20 != -1 )
    {
      life_list = scope_owner->source_analysis_or_payload_24;
      if ( *((_BYTE *)life_list + 20) == 102 )
      {
        cell = (int *)*life_list;
        while ( cell && *((_BYTE *)cell + 20) == 81 )
        {
          next_cell = (int *)*cell;
          if ( (((unsigned int)cell[1] >> 28) & 7) != 0 || (*((_BYTE *)cell + 10) & 4) != 0 )
          {
            if ( (((unsigned int)cell[1] >> 28) & 7) != 0 && (*((_BYTE *)cell + 10) & 4) == 0 )
            {
              home_handle = get_act_handle(cell[11]);
              if ( home_unused_by_sources(
                     (int)home_handle->owner_0c,
                     (int)home_handle,
                     scope_owner,
                     ((unsigned int)cell[1] >> 28) & 7,
                     cell[1] & 0xFFFFFFF | ((cell[1] & 0x8000000) == 0 ? 0 : 0xF0000000)) )
              {
                cell[2] |= 0x40000u;
              }
            }
          }
          else
          {
            shared_handle = get_act_handle(cell[11]);
            if ( common_binding_of_sources((int)shared_handle->owner_0c, (int)shared_handle, scope_owner) )
              cell[2] |= 0x40000u;
          }
          if ( next_cell && *((_BYTE *)next_cell + 20) == 81 && (((unsigned int)cell[1] >> 28) & 7) != 0 && cell[1] == next_cell[1] )
            remove_life(life_list, next_cell);
          else
            cell = next_cell;
        }
        if ( life_list[1] == 2 || life_list[1] == 1 )
        {
          life_count = life_list[1];
          first_cell = (int *)*life_list;
          if ( life_count == 2 )
            second_cell = (_DWORD *)*first_cell;
          if ( life_count == 1 || !second_cell[1] )
          {
            union_bitmap = bv_new(statement_count, 0);
            for ( binding = scope_owner->first_binding_58; binding; binding = binding->next_in_owner_list_candidate )
            {
              if ( !binding->redirect_binding_20 )
                bv_or(union_bitmap, binding->statement_index_bitmap_2c);
            }
            if ( life_list[11]
              && bv_is_sub_null(*(_DWORD **)(life_list[11] + 16), union_bitmap) )
            {
              head_word = first_cell[1];
              if ( ((head_word >> 28) & 7) == 1 )
                *((_BYTE *)life_list + 20) = 97;
              else
                *((_BYTE *)life_list + 20) = 96;
              life_list[1] = head_word & 0xFFFFFFF | ((head_word & 0x8000000) == 0 ? 0 : 0xF0000000);
              if ( !head_word )
                ccm_template_error(str_remove_lives);
              if ( life_count == 2 )
                *life_list = *second_cell;
              else
                *life_list = *first_cell;
            }
            free_bitmap(union_bitmap);
          }
        }
      }
    }
    result = scope_owner->next_in_source_owner_list_00;
  }
  return result;
}
