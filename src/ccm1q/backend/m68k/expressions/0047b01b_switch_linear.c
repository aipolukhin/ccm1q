/* 0047b01b switch_linear (READ: emit_switch's 'linearu' emitter (the strategy table's entry 0): a compare (0x56) and conditional branch per case, the default jump unless the switch falls into it) */
#include "ccm1q_raw.h"
extern int __cdecl switch_range(int, _DWORD *) __asm__("FUN_0047a669");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char opt_27 __asm__("DAT_004be667");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_case_0x[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern void __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_0045008c");
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern char str_default[] __asm__("s_;_default_004ae2d8");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
void __cdecl switch_linear(int case_table, _DWORD *switch_action, _DWORD *range) __asm__("FUN_0047b01b");

void __cdecl switch_linear(int case_table, _DWORD *switch_action, _DWORD *range)
{
  SdsNodeCandidate *case_constant; // eax
  unsigned int rest_start; // [esp+Ch] [ebp-7Ch]
  unsigned int rest_index; // [esp+10h] [ebp-78h]
  _DWORD *rest_chunk; // [esp+14h] [ebp-74h]
  char rest_default; // [esp+18h] [ebp-70h]
  unsigned int case_label; // [esp+1Ch] [ebp-6Ch]
  char case_text[68]; // [esp+20h] [ebp-68h] BYREF
  unsigned int case_value; // [esp+64h] [ebp-24h]
  _DWORD *selector; // [esp+68h] [ebp-20h]
  unsigned int case_index; // [esp+6Ch] [ebp-1Ch]
  SdsTypeHeaderCandidate *selector_type[2]; // [esp+70h] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *case_compare; // [esp+78h] [ebp-10h]
  int value_shift; // [esp+7Ch] [ebp-Ch]
  _DWORD *case_chunk; // [esp+80h] [ebp-8h]
  _DWORD *chunk_cursor; // [esp+84h] [ebp-4h]

  value_shift = switch_range((int)switch_action, range);
  selector = (_DWORD *)switch_action[12];
  copy_words8(selector_type, selector);
  for ( case_chunk = *(_DWORD **)(case_table + 4); case_chunk; case_chunk = (_DWORD *)*case_chunk )
  {
    for ( case_index = 0; case_chunk[1] > case_index; ++case_index )
    {
      chunk_cursor = case_chunk;
      case_label = *(_DWORD *)(case_chunk[2 * case_index + 3] + 12);
      case_value = case_chunk[2 * case_index + 2] >> value_shift;
      if ( opt_27 )
      {
        if ( *(_DWORD *)(switch_action[10] + 12) == case_label )
        {
          rest_start = case_index + 1;
          rest_default = 1;
          for ( rest_chunk = case_chunk; rest_default && rest_chunk; rest_chunk = (_DWORD *)*rest_chunk )
          {
            for ( rest_index = rest_start; rest_default && rest_chunk[1] > rest_index; ++rest_index )
            {
              if ( rest_chunk[2 * rest_index + 3] != switch_action[10] )
                rest_default = 0;
            }
            rest_start = 0;
          }
          if ( rest_default )
            break;
        }
      }
      case_compare = (SdsTypeHeaderCandidate *)backend_copy_expression_node(selector);
      case_constant = make_typed_constant(case_value, selector_type);
      case_compare = (SdsTypeHeaderCandidate *)make_node(0x56u, (unsigned int)case_compare, (unsigned int)case_constant, int_type_header);
      lib_sprintf(case_text, str_case_0x, case_value << value_shift, case_value << value_shift);
      emit_conditional_branch(case_compare, case_label, case_text);
    }
  }
  if ( !opt_27 || !falls_into(switch_action, switch_action[10]) )
    emit_jump_to_label(branch_always_code, *(_DWORD *)(switch_action[10] + 12), str_default);
}
