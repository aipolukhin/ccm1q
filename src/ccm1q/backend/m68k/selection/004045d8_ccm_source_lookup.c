/* 004045d8. Check whether source-variable policy allows lookup and optionally require an
 * available class register. */
#include "ccm1q_raw.h"
extern char opt_24 __asm__("DAT_004be664");
extern int __cdecl class_register_free(_BYTE *) __asm__("FUN_004341cc");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern char has_inline_asm __asm__("DAT_004be87c");
int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");

int __cdecl ccm_source_lookup(
        SdsSourceVariableAnalysisCandidate *source_variable,
        int require_register_lookup,
        int force_policy)
{
  int result; // eax
  BOOL policy_blocks_lookup; // [esp+10h] [ebp-8h]

  result = false;
  if ( (source_variable->flags_08 & 0x400) == 0
    && !ccm_qualifier_test(&source_variable->type_header, 0x80u, 2u)
    && (!has_inline_asm || (source_variable->flags_08 & 0x1000) == 0) )
  {
    if ( force_policy )
      policy_blocks_lookup = 0;
    else
      policy_blocks_lookup = !opt_24 && (source_variable->flags_08 & 0x400800) == 0;
    if ( !policy_blocks_lookup && (!require_register_lookup
      || class_register_free(&source_variable->type_header.kind_qualifiers) != -1) )
      return true;
  }
  return result;
}
