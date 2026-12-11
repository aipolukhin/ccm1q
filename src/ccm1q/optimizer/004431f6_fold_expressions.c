/* 004431f6 fold_expressions (READ: calls fold_exp, fold_last, fold_intermediate on each block's definitions; called in analyze_flow's dead-code loop and by 004431d0) */
#include "ccm1q_raw.h"
extern char opt_67 __asm__("DAT_004be6a7");
extern int __cdecl bbc_hascode(int a1) __asm__("FUN_0040a4e6");
extern _DWORD __cdecl lv_repair_block(int *) __asm__("FUN_00456e6c");
extern _DWORD __cdecl sole_definition_reference(_DWORD *) __asm__("FUN_004451a0");
extern _DWORD __cdecl item_tree(int) __asm__("FUN_004452d4");
extern _DWORD __cdecl fold_constants(_DWORD *, int, int, _DWORD *) __asm__("FUN_004436fc");
extern _DWORD __cdecl find_fold_use(_DWORD *, int, int *, int) __asm__("FUN_00443b70");
extern _DWORD __cdecl fold_exp(int *, _DWORD *, int) __asm__("FUN_00444466");
extern _DWORD __cdecl fold_last(int *, _DWORD *, int) __asm__("FUN_00444704");
extern int __cdecl copy_ian_asn(int a1, void *source_context) __asm__("FUN_00404aae");
extern _DWORD __cdecl refresh_moved_objects(int *, _DWORD *, int) __asm__("FUN_0044440d");
extern _DWORD __cdecl foldable_constant_definition(_DWORD *, int) __asm__("FUN_0044362f");
extern _DWORD __cdecl fold_intermediate(int *, _DWORD *, int, int, _DWORD *) __asm__("FUN_004450a3");
extern _DWORD __cdecl can_fold_complex(int *, _DWORD *, int, int *) __asm__("FUN_004448fb");
extern _DWORD __cdecl fold_complex(int *, _DWORD *, int, int, _DWORD *) __asm__("FUN_00444c43");
extern _DWORD __cdecl is_fold_inter(int *, _DWORD *, int, int *) __asm__("FUN_00444e23");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl fold_expressions(int *block_list, int fold_mode, _DWORD *changed_word, int allow_uses) __asm__("FUN_004431f6");

int __cdecl fold_expressions(int *block_list, int fold_mode, _DWORD *changed_word, int allow_uses)
{
  int definition_tree; // eax
  int constants_folded; // eax
  int use_kind; // [esp+Ch] [ebp-40h]
  char next_kind; // [esp+18h] [ebp-34h]
  int fold_target; // [esp+1Ch] [ebp-30h] BYREF
  int next_item; // [esp+20h] [ebp-2Ch]
  int next_tree; // [esp+24h] [ebp-28h]
  int use_record; // [esp+28h] [ebp-24h] BYREF
  int folded_use; // [esp+2Ch] [ebp-20h]
  int use_item; // [esp+30h] [ebp-1Ch]
  int definition_node; // [esp+34h] [ebp-18h]
  int sole_use; // [esp+38h] [ebp-14h]
  _DWORD *definition_item; // [esp+3Ch] [ebp-10h]
  int block_changed; // [esp+40h] [ebp-Ch]
  int *fold_block; // [esp+44h] [ebp-8h]
  int any_changed; // [esp+48h] [ebp-4h]

  *changed_word = 0;
  any_changed = 0;
  if ( !opt_67 )
    return any_changed;
  fold_block = block_list;
LABEL_4:
  if ( fold_block )
  {
    block_changed = 0;
    for ( definition_item = (_DWORD *)fold_block[6]; ; definition_item = (_DWORD *)definition_item[1] )
    {
      if ( !definition_item )
      {
        if ( block_changed )
        {
          bbc_hascode((int)fold_block);
          lv_repair_block(fold_block);
        }
        any_changed |= block_changed;
        fold_block = (int *)*fold_block;
        goto LABEL_4;
      }
      sole_use = sole_definition_reference(definition_item);
      if ( sole_use )
      {
        if ( foldable_constant_definition(definition_item, sole_use) )
        {
          definition_tree = item_tree(definition_item);
          constants_folded = fold_constants(definition_item, sole_use, definition_tree, changed_word);
          block_changed |= constants_folded;
        }
        else if ( allow_uses )
        {
          use_kind = find_fold_use(definition_item, sole_use, &use_record, fold_mode);
          if ( use_kind == 1 )
          {
            folded_use = fold_exp(fold_block, definition_item, use_record);
          }
          else if ( use_kind == 4 )
          {
            folded_use = fold_mode ? fold_last(fold_block, definition_item, use_record) : 0;
          }
          else
          {
            folded_use = 0;
          }
          if ( folded_use )
          {
            use_item = *(_DWORD *)(use_record + 4);
            if ( fold_mode )
              copy_ian_asn(use_item, definition_item);
            else
              refresh_moved_objects(fold_block, definition_item, use_item);
            block_changed |= folded_use;
          }
        }
      }
      else if ( allow_uses )
      {
        definition_node = item_tree(definition_item);
        if ( definition_node )
        {
          if ( (backend_opcode_class_flags[*(char *)(definition_node + 10)] & 0x84) != 0 )
          {
            for ( next_item = definition_item[1]; next_item; next_item = *(_DWORD *)(next_item + 4) )
            {
              next_tree = item_tree(next_item);
              if ( next_tree )
                break;
            }
            if ( next_item )
            {
              next_kind = *(_BYTE *)(*(_DWORD *)(next_item + 16) + 21);
              if ( next_kind == 23 && is_fold_inter(fold_block, definition_item, definition_node, &fold_target) )
              {
                fold_intermediate(fold_block, definition_item, definition_node, fold_target, changed_word);
                block_changed |= 1u;
                if ( fold_mode )
                  goto LABEL_37;
                refresh_moved_objects(fold_block, definition_item, fold_block[7]);
              }
              else
              {
                for ( next_item = definition_item[1]; fold_mode; next_item = *(_DWORD *)(next_item + 4) )
                {
                  if ( !next_item )
                    break;
                  next_tree = item_tree(next_item);
                  if ( next_tree )
                    break;
                }
                if ( next_item )
                  next_kind = *(_BYTE *)(*(_DWORD *)(next_item + 16) + 21);
                if ( next_kind == 23 && can_fold_complex(fold_block, definition_item, definition_node, &fold_target) && fold_complex(fold_block, definition_item, definition_node, fold_target, changed_word) )
                {
                  block_changed |= 1u;
                  if ( fold_mode )
                  {
LABEL_37:
                    copy_ian_asn(fold_block[7], definition_item);
                    continue;
                  }
                  refresh_moved_objects(fold_block, definition_item, fold_block[7]);
                }
              }
            }
          }
        }
      }
    }
  }
  return any_changed;
}
