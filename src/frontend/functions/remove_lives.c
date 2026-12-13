#include "compiler_abi.h"
extern SdsSourceScopeOwner *scope_owner_list;
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
extern int __cdecl home_unused_by_sources(int, int, SdsSourceScopeOwner *owner, int, int);
extern SdsSourceBinding *__cdecl common_binding_of_sources(int, int, SdsSourceScopeOwner *owner);
extern unsigned int *__cdecl remove_life(unsigned int *, unsigned int *);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl ccm_template_error(char *Source);
extern char str_remove_lives[];
extern int __cdecl bv_is_sub_null(unsigned int *, unsigned int *);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
SdsSourceScopeOwner *remove_lives();

SdsSourceScopeOwner *remove_lives()
{
  SdsSourceScopeOwner *result;
  unsigned int head_word;
  SdsBitmapChunk *union_bitmap;
  struct SdsSourceBinding *binding;
  int life_count;
  unsigned int *second_cell;
  int *first_cell;
  SdsEventHandleRecord *home_handle;
  SdsEventHandleRecord *shared_handle;
  int *next_cell;
  int *cell;
  unsigned int *life_list;
  SdsSourceScopeOwner *scope_owner;

  result = scope_owner_list;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
  {
    if ( scope_owner->membership_index != -1 )
    {
      life_list = scope_owner->source_analysis_or_payload;
      if ( *((unsigned char *)life_list + 20) == 102 )
      {
        cell = (int *)*life_list;
        while ( cell && *((unsigned char *)cell + 20) == 81 )
        {
          next_cell = (int *)*cell;
          if ( (((unsigned int)cell[1] >> 28) & 7) != 0 || (*((unsigned char *)cell + 10) & 4) != 0 )
          {
            if ( (((unsigned int)cell[1] >> 28) & 7) != 0 && (*((unsigned char *)cell + 10) & 4) == 0 )
            {
              home_handle = get_act_handle(cell[11]);
              if ( home_unused_by_sources(
                     (int)home_handle->owner,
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
            if ( common_binding_of_sources((int)shared_handle->owner, (int)shared_handle, scope_owner) )
              cell[2] |= 0x40000u;
          }
          if ( next_cell && *((unsigned char *)next_cell + 20) == 81 && (((unsigned int)cell[1] >> 28) & 7) != 0 && cell[1] == next_cell[1] )
            remove_life(life_list, next_cell);
          else
            cell = next_cell;
        }
        if ( life_list[1] == 2 || life_list[1] == 1 )
        {
          life_count = life_list[1];
          first_cell = (int *)*life_list;
          if ( life_count == 2 )
            second_cell = (unsigned int *)*first_cell;
          if ( life_count == 1 || !second_cell[1] )
          {
            union_bitmap = bv_new(statement_count, 0);
            for ( binding = scope_owner->first_binding; binding; binding = binding->next_in_owner_list_candidate )
            {
              if ( !binding->redirect_binding )
                bv_or(union_bitmap, binding->statement_index_bitmap);
            }
            if ( life_list[11]
              && bv_is_sub_null(*(unsigned int **)(life_list[11] + 16), union_bitmap) )
            {
              head_word = first_cell[1];
              if ( ((head_word >> 28) & 7) == 1 )
                *((unsigned char *)life_list + 20) = 97;
              else
                *((unsigned char *)life_list + 20) = 96;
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
    result = scope_owner->next_in_source_owner_list;
  }
  return result;
}
