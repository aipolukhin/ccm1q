/* 00403615 alloc_locvar (BINARY_TAG: string alloc_locvar) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_alloc_locvar[] __asm__("s_alloc_locvar_004a14f0");
extern char opt_29 __asm__("DAT_004be669");
extern int __cdecl record_allocation(int, char, int) __asm__("FUN_00402b7c");
extern int __cdecl test_and_mark_binding(int) __asm__("FUN_004035da");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern char opt_24 __asm__("DAT_004be664");
extern int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");
extern int __cdecl alloc_register_binding(SdsSourceVariableAnalysisCandidate *source_variable, SdsSourceBindingCandidate *binding) __asm__("FUN_00402c7f");
int __cdecl alloc_locvar(SdsSourceBindingCandidate *binding, SdsSourceVariableAnalysisCandidate *source_variable, signed __int8 *already_placed) __asm__("FUN_00403615");

int __cdecl alloc_locvar(
        SdsSourceBindingCandidate *binding,
        SdsSourceVariableAnalysisCandidate *source_variable,
        signed __int8 *already_placed)
{
  if ( source_variable->storage_class_14 == 97 )
  {
    if ( opt_29 )
      ccm_template_error(str_alloc_locvar);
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
  else if ( ccm_source_lookup(source_variable, 0, 1)
         && ((source_variable->flags_08 & 0x400800) != 0
          || opt_24 && cost_threshold(binding->cost_kind_31, *already_placed) < binding->weighted_score_48)
         && alloc_register_binding(source_variable, binding) )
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
    if ( *already_placed )
      binding->binding_flags |= 0x80u;
    return test_and_mark_binding((int)binding);
  }
}
