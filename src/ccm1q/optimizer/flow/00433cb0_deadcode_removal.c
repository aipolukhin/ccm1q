/* 00433cb0 deadcode_removal (BINARY_TAG: prints "deadcode removal:" under opt_5b; an assignment whose definition is never used becomes action kind 29 (or effects_of of its right side)) */
#include "ccm1q_raw.h"
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl push_diagnostic_position(int a1) __asm__("FUN_0041ba4c");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char unused_value_warning __asm__("DAT_004a5ae0");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern BOOL warning_enabled(int, const char *, ...) __asm__("FUN_0045584f");
extern char opt_68 __asm__("DAT_004be6a8");
extern int __cdecl effects_of(int a1) __asm__("FUN_0040b97b");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl refind_item_objects(void *, SdsNodeCandidate *) __asm__("FUN_00461d9d");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_deadcode_removal[] __asm__("s_deadcode_removal:_004a5b0c");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char newline_text[] __asm__("DAT_004a5b20");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl bbc_hascode(int a1) __asm__("FUN_0040a4e6");
extern void __cdecl lv_repair_action(int) __asm__("FUN_004571e9");
extern char opt_67 __asm__("DAT_004be6a7");
extern BOOL __cdecl bv_test(_DWORD *a1, unsigned int a2) __asm__("FUN_00410c9c");
extern int __cdecl assigns_memory_result(int) __asm__("FUN_0043da51");
extern int __cdecl lv_repair_block(int) __asm__("FUN_00456e6c");
int __cdecl deadcode_removal(_DWORD *block, _DWORD *block_emptied) __asm__("FUN_00433cb0");

int __cdecl deadcode_removal(_DWORD *block, _DWORD *block_emptied)
{
  int item_action; // [esp+20h] [ebp-40h]
  int action_tree; // [esp+24h] [ebp-3Ch]
  SdsNodeCandidate *side_effects; // [esp+24h] [ebp-3Ch]
  int target_variable; // [esp+28h] [ebp-38h]
  int target_node; // [esp+2Ch] [ebp-34h]
  int target_variable_node; // [esp+2Ch] [ebp-34h]
  int defined_symbol; // [esp+30h] [ebp-30h]
  int defined_object; // [esp+34h] [ebp-2Ch]
  int *reference; // [esp+38h] [ebp-28h]
  int reference_count; // [esp+3Ch] [ebp-24h]
  int item_expression; // [esp+40h] [ebp-20h]
  int *sole_definition; // [esp+44h] [ebp-1Ch]
  int lifetime_item; // [esp+4Ch] [ebp-14h]
  int block_changed; // [esp+50h] [ebp-10h]
  int removed_any; // [esp+5Ch] [ebp-4h]

  removed_any = 0;
  *block_emptied = 0;
  if ( opt_67 || opt_68 )
  {
    while ( block )
    {
      block_changed = 0;
      for ( lifetime_item = block[6]; lifetime_item; lifetime_item = *(_DWORD *)(lifetime_item + 4) )
      {
        if ( *(_DWORD *)(lifetime_item + 24) && *(_BYTE *)(*(_DWORD *)(lifetime_item + 16) + 21) == 1 )
        {
          sole_definition = nullptr;
          reference_count = 0;
          for ( reference = *(int **)(lifetime_item + 28); reference; reference = (int *)*reference )
          {
            if ( !reference[3] && *((_BYTE *)reference + 33) && *((_BYTE *)reference + 36) )
            {
              reference_count += *((unsigned __int8 *)reference + 33);
              sole_definition = reference;
            }
            else if ( reference[3] )
            {
              if ( *((_BYTE *)reference + 38) )
              {
                ++reference_count;
                sole_definition = nullptr;
              }
            }
          }
          if ( reference_count == 1 )
          {
            if ( sole_definition )
            {
              item_expression = item_tree(lifetime_item);
              if ( (backend_opcode_class_flags[*(char *)(item_expression + 10)] & 0x84) != 0 )
              {
                defined_object = sole_definition[4];
                if ( !bv_test(*(_DWORD **)(lifetime_item + 52), *(_DWORD *)(defined_object + 32)) && !assigns_memory_result(item_expression) )
                {
                  defined_symbol = *(_DWORD *)(defined_object + 36);
                  if ( warning_enabled(opt_68, &unused_value_warning)
                    && defined_symbol
                    && (*(_BYTE *)(defined_symbol + 10) & 0x40) == 0
                    && *(_BYTE *)(defined_symbol + 48) )
                  {
                    push_diagnostic_position(*(_DWORD *)lifetime_item);
                    report_warning_with_text(&unused_value_warning, defined_symbol + 48);
                    pop_diagnostic_position();
                  }
                  if ( opt_67 )
                  {
                    item_action = *(_DWORD *)(lifetime_item + 16);
                    action_tree = *(_DWORD *)(item_action + 24);
                    target_node = *(_DWORD *)(action_tree + 28);
                    if ( *(_BYTE *)(target_node + 10) == 19 )
                    {
                      target_variable_node = *(_DWORD *)(target_node + 28);
                      if ( *(_BYTE *)(target_variable_node + 10) == 9 )
                      {
                        target_variable = *(_DWORD *)(target_variable_node + 28);
                        if ( (*(_DWORD *)(target_variable + 8) & 0x400000) != 0 )
                        {
                          if ( *(_DWORD *)(target_variable + 36) )
                            *(_DWORD *)(target_variable + 8) &= 0xFFFDFFFD;
                        }
                      }
                    }
                    if ( (backend_opcode_class_flags[*(char *)(item_expression + 10)] & 0x40) != 0 )
                      side_effects = (SdsNodeCandidate *)effects_of(*(_DWORD *)(action_tree + 32));
                    else
                      side_effects = nullptr;
                    *(_DWORD *)(lifetime_item + 28) = 0;
                    if ( side_effects )
                    {
                      *(_DWORD *)(item_action + 24) = side_effects;
                      refind_item_objects((void *)lifetime_item, side_effects);
                    }
                    else
                    {
                      *(_BYTE *)(item_action + 21) = 29;
                      if ( opt_5b_function_dump )
                      {
                        lib_printf(str_deadcode_removal);
                        print_hex_word(&debug_output_file, item_action);
                        lib_printf(newline_text);
                      }
                      if ( !bbc_hascode((int)block) )
                        *block_emptied = 1;
                    }
                    lv_repair_action(lifetime_item);
                    block_changed = 1;
                  }
                }
              }
            }
          }
        }
      }
      if ( block_changed )
      {
        removed_any = 1;
        lv_repair_block((int)block);
      }
      block = (_DWORD *)*block;
    }
  }
  return removed_any;
}
