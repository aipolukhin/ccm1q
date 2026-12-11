/* 0045164b set_objref_life (BINARY_TAG: string set_objref_life) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_set_objref_life[] __asm__("s_set_objref_life_004a7934");
SdsSourceBindingCandidate *__cdecl set_objref_life(void *context, void *owner_identity, SdsSourceBindingCandidate *selected_binding) __asm__("FUN_0045164b");

SdsSourceBindingCandidate *__cdecl set_objref_life(
        void *context,
        void *owner_identity,
        SdsSourceBindingCandidate *selected_binding)
{
  SdsSourceBindingCandidate *result; // eax
  SdsSourceBindingCandidate *use_binding; // [esp+Ch] [ebp-8h]

  result = (SdsSourceBindingCandidate *)find_rewrite_use(context, owner_identity, 0);
  use_binding = result;
  if ( result )
  {
    if ( result->previous_in_cost_order )
    {
      if ( result->previous_in_cost_order != selected_binding )
        ccm_template_error(str_set_objref_life);
    }
    use_binding->previous_in_cost_order = selected_binding;
    return selected_binding;
  }
  return result;
}
