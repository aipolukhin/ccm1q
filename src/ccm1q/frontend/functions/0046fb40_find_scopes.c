/* 0046fb40 find_scopes (BINARY_PREFIX: strings find_scopes - ...) */
#include "ccm1q_raw.h"
extern void __cdecl copy_first_child_links(_DWORD *) __asm__("FUN_0040ac85");
extern _DWORD *function_block_scope __asm__("DAT_004be880");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern int __cdecl bv_count_bits(_DWORD *) __asm__("FUN_00411537");
extern int __cdecl outer_of_function_scope(int) __asm__("FUN_0046fe71");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_find_scopes_6[] __asm__("s_find_scopes_-_6_004acf48");
extern char str_find_scopes_unknown_action[] __asm__("s_find_scopes_-_unknown_action_004acf58");
_DWORD *__cdecl find_scopes(_DWORD *first_block) __asm__("FUN_0046fb40");

_DWORD *__cdecl find_scopes(_DWORD *first_block)
{
  _DWORD *result; // eax
  SdsBitmapChunkCandidate *parent_bitmap; // [esp+10h] [ebp-20h]
  int next_sibling; // [esp+14h] [ebp-1Ch]
  SdsBitmapChunkCandidate *function_bitmap; // [esp+18h] [ebp-18h]
  int action_item; // [esp+1Ch] [ebp-14h]
  int *action; // [esp+20h] [ebp-10h]
  SdsBitmapChunkCandidate *bitmap; // [esp+24h] [ebp-Ch]
  _DWORD *block; // [esp+28h] [ebp-8h]
  _DWORD *scope; // [esp+2Ch] [ebp-4h]

  copy_first_child_links(function_block_scope);
  scope = function_block_scope;
  bitmap = bv_new(statement_count, statement_count == 1);
  scope[4] = bitmap;
  scope[5] = bv_count_bits(bitmap);
  result = first_block;
  for ( block = first_block; block; block = (_DWORD *)*block )
  {
    for ( action = (int *)block[4]; action; action = (int *)*action )
    {
      action_item = action[3];
      if ( action_item )
      {
        *(_DWORD *)(action_item + 20) = outer_of_function_scope((int)scope);
        bv_set(bitmap, *(_DWORD *)(action_item + 24), 1);
        if ( scope )
          ++scope[5];
      }
      switch ( *((_BYTE *)action + 21) )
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
            function_bitmap = function_block_scope == scope ? bitmap : nullptr;
            scope = (_DWORD *)scope[3];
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
            scope = (_DWORD *)*scope;
            scope[3] = next_sibling;
            if ( !scope )
              ccm_template_error(str_find_scopes_6);
            parent_bitmap = (SdsBitmapChunkCandidate *)scope[4];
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
    result = (_DWORD *)*block;
  }
  return result;
}
