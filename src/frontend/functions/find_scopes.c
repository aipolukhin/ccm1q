#include "compiler_abi.h"
extern void __cdecl copy_first_child_links(unsigned int *);
extern unsigned int *function_block_scope;
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern int __cdecl bv_count_bits(unsigned int *);
extern int __cdecl outer_of_function_scope(int);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl ccm_template_error(char *Source);
extern char str_find_scopes_6[];
extern char str_find_scopes_unknown_action[];
unsigned int *__cdecl find_scopes(unsigned int *first_block);

unsigned int *__cdecl find_scopes(unsigned int *first_block)
{
  unsigned int *result;
  SdsBitmapChunk *parent_bitmap;
  int next_sibling;
  SdsBitmapChunk *function_bitmap;
  int action_item;
  int *action;
  SdsBitmapChunk *bitmap;
  unsigned int *block;
  unsigned int *scope;

  copy_first_child_links(function_block_scope);
  scope = function_block_scope;
  bitmap = bv_new(statement_count, statement_count == 1);
  scope[4] = bitmap;
  scope[5] = bv_count_bits(bitmap);
  result = first_block;
  for ( block = first_block; block; block = (unsigned int *)*block )
  {
    for ( action = (int *)block[4]; action; action = (int *)*action )
    {
      action_item = action[3];
      if ( action_item )
      {
        *(unsigned int *)(action_item + 20) = outer_of_function_scope((int)scope);
        bv_set(bitmap, *(unsigned int *)(action_item + 24), 1);
        if ( scope )
          ++scope[5];
      }
      switch ( *((unsigned char *)action + 21) )
      {
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x17:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
          continue;
        case 0x18:
          if ( scope )
          {
            function_bitmap = function_block_scope == scope ? bitmap : 0;
            scope = (unsigned int *)scope[3];
            if ( scope )
            {
              bitmap = bv_new(statement_count, statement_count == 1);
              if ( function_bitmap )
                bv_or(bitmap, function_bitmap);
              scope[4] = bitmap;
              scope[5] = bv_count_bits(bitmap);
            }
          }
          break;
        case 0x19:
          if ( scope && *scope )
          {
            next_sibling = scope[2];
            scope = (unsigned int *)*scope;
            scope[3] = next_sibling;
            if ( !scope )
              ccm_template_error(str_find_scopes_6);
            parent_bitmap = (SdsBitmapChunk *)scope[4];
            bv_or(parent_bitmap, bitmap);
            bitmap = parent_bitmap;
            scope[5] = bv_count_bits(parent_bitmap);
          }
          break;
        default:
          ccm_template_error(str_find_scopes_unknown_action);
          break;
      }
    }
    result = (unsigned int *)*block;
  }
  return result;
}
