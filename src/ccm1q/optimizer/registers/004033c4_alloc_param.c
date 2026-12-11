/* 004033c4 alloc_param (BINARY_TAG: string alloc_param) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_alloc_param[] __asm__("s_alloc_param_004a14e4");
extern char opt_29 __asm__("DAT_004be669");
extern int __cdecl record_allocation(int, char, int) __asm__("FUN_00402b7c");
extern int __cdecl test_and_mark_binding(int) __asm__("FUN_004035da");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");
extern char opt_24 __asm__("DAT_004be664");
extern char has_inline_asm __asm__("DAT_004be87c");
extern int __cdecl alloc_register_binding(SdsSourceVariableAnalysisCandidate *source_variable, SdsSourceBindingCandidate *binding) __asm__("FUN_00402c7f");
int __cdecl alloc_param(SdsSourceBindingCandidate *binding, SdsSourceVariableAnalysisCandidate *source_variable, signed __int8 *already_placed) __asm__("FUN_004033c4");

int __cdecl alloc_param(
        SdsSourceBindingCandidate *binding,
        SdsSourceVariableAnalysisCandidate *source_variable,
        signed __int8 *already_placed)
{
  struct SdsSourceBindingCandidate *alias; // [esp+Ch] [ebp-14h]
  bool first_bit; // [esp+10h] [ebp-10h]
  int weighted_score_48; // [esp+14h] [ebp-Ch]
  char decided; // [esp+18h] [ebp-8h]

  if ( source_variable->storage_class_14 == 97 )
  {
    if ( opt_29 )
      ccm_template_error(str_alloc_param);
    record_allocation((int)binding, 97, source_variable->storage_value_04);
    if ( *already_placed )
    {
      return 1;
    }
    else
    {
      *already_placed = 1;
      return 0;
    }
  }
  else
  {
    if ( !ccm_source_lookup(source_variable, 0, 0) )
      return test_and_mark_binding((int)binding);
    decided = 0;
    if ( (source_variable->flags_08 & 0x800) != 0 && (has_inline_asm || binding->cost_count_38) )
    {
      decided = 1;
    }
    else if ( opt_24 )
    {
      if ( (binding->binding_flags & 0x20) != 0 )
      {
        first_bit = 0;
        for ( alias = binding->alias_next_candidate; !first_bit && alias; alias = alias->alias_next_candidate )
        {
          if ( (alias->binding_flags & 0x81) == 0 )
            first_bit = bv_test(&alias->statement_index_bitmap_2c->next, 0);
        }
      }
      else
      {
        first_bit = bv_test(&binding->statement_index_bitmap_2c->next, 0);
      }
      weighted_score_48 = binding->weighted_score_48;
      if ( !first_bit && cost_threshold(binding->cost_kind_31 & 7 | 8, *already_placed) < weighted_score_48
        || cost_threshold(binding->cost_kind_31, *already_placed) < weighted_score_48 )
      {
        decided = 1;
      }
    }
    if ( decided && alloc_register_binding(source_variable, binding) )
    {
      if ( *already_placed )
      {
        return 1;
      }
      else
      {
        *already_placed = 1;
        return 0;
      }
    }
    else
    {
      return test_and_mark_binding((int)binding);
    }
  }
}
