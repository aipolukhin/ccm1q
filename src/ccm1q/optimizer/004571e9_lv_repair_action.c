/* 004571e9 lv_repair_action (BINARY_PREFIX: strings LV_repair_action - ...) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_lv_repair_action_action[] __asm__("s_LV_repair_action:_action:_004a7cbc");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a7cd8[] __asm__("DAT_004a7cd8");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_lv_repair_action[] __asm__("s_lv_repair_action_004a7cdc");
extern SdsBitmapChunkCandidate *__cdecl alias_class_owners(unsigned int class_index) __asm__("FUN_00457d5a");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern unsigned int ccm1q_ref_004bd658 __asm__("DAT_004bd658");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
void __cdecl lv_repair_action(int flow_statement) __asm__("FUN_004571e9");

void __cdecl lv_repair_action(int flow_statement)
{
  int entry_index; // [esp+Ch] [ebp-20h]
  int entry_count; // [esp+10h] [ebp-1Ch]
  _DWORD *chunk; // [esp+14h] [ebp-18h]
  unsigned int bit_index; // [esp+18h] [ebp-14h]
  const SdsBitmapChunkCandidate *owners; // [esp+1Ch] [ebp-10h]
  int *use_record; // [esp+24h] [ebp-8h]

  if ( opt_30_scope_lifetimes )
  {
    if ( opt_5b_function_dump )
    {
      lib_printf(str_lv_repair_action_action);
      print_hex_word(&debug_output_file, *(_DWORD *)(flow_statement + 16));
      lib_printf(ccm1q_ref_004a7cd8);
    }
    if ( *(_DWORD *)(flow_statement + 60) )
    {
      bv_clear(*(SdsBitmapChunkCandidate **)(flow_statement + 60));
      bv_clear(*(SdsBitmapChunkCandidate **)(flow_statement + 56));
    }
    else
    {
      ccm_template_error(str_lv_repair_action);
    }
    if ( *(_BYTE *)(*(_DWORD *)(flow_statement + 12) + 36) != 7 || *(_DWORD *)(*(_DWORD *)(flow_statement + 12) + 28) != flow_statement )
    {
      for ( use_record = *(int **)(flow_statement + 28); use_record; use_record = (int *)*use_record )
      {
        if ( use_record[3] )
        {
          owners = alias_class_owners(use_record[3]);
          bv_or(*(SdsBitmapChunkCandidate **)(flow_statement + 56), owners);
        }
        else
        {
          bit_index = *(_DWORD *)(use_record[4] + 32);
          if ( bit_index != -1 )
          {
            if ( *((unsigned __int8 *)use_record + 32) != *((unsigned __int8 *)use_record + 34) )
              bv_set(*(SdsBitmapChunkCandidate **)(flow_statement + 56), bit_index, 1);
            if ( *((_BYTE *)use_record + 33) )
            {
              for ( chunk = (_DWORD *)use_record[7]; chunk; chunk = (_DWORD *)*chunk )
              {
                entry_count = chunk[1];
                for ( entry_index = 0; entry_index < entry_count; ++entry_index )
                {
                  if ( chunk[entry_index + 2] >= ccm1q_ref_004bd658 )
                    bv_set(*(SdsBitmapChunkCandidate **)(flow_statement + 60), bit_index, 1);
                }
              }
              bv_set(*(SdsBitmapChunkCandidate **)(flow_statement + 60), bit_index, 1);
            }
          }
        }
      }
      bv_sub(*(SdsBitmapChunkCandidate **)(flow_statement + 60), *(const SdsBitmapChunkCandidate **)(flow_statement + 56));
    }
  }
}
