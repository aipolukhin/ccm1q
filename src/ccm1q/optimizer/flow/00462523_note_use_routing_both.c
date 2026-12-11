/* 00462523 note_use_routing_both (READ: the current handle's use of an identity, both routing counts) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern void *current_use_context __asm__("DAT_004b8790");
extern void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use) __asm__("FUN_00461c06");
void __cdecl note_use_routing_both(SdsNodeCandidate *expression_or_null, void *owner_identity, int suppress_counting) __asm__("FUN_00462523");

void __cdecl note_use_routing_both(SdsNodeCandidate *expression_or_null, void *owner_identity, int suppress_counting)
{
  SdsSourceRewriteUseCandidate *source_use; // [esp+Ch] [ebp-8h]

  if ( owner_identity )
  {
    source_use = find_rewrite_use(current_use_context, owner_identity, 1);
    set_expression_use(expression_or_null, source_use);
    if ( !suppress_counting )
    {
      ++source_use->routing_flag_20;
      ++source_use->routing_flag_22;
      source_use->phase_data_08 = (unsigned int)expression_or_null;
    }
  }
}
