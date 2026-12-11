/* 00462618 note_use_multiplicity (READ: the current handle's use of an identity, its multiplicity) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern void *current_use_context __asm__("DAT_004b8790");
extern void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use) __asm__("FUN_00461c06");
void __cdecl note_use_multiplicity(SdsNodeCandidate *expression_or_null, void *owner_identity, int suppress_counting) __asm__("FUN_00462618");

void __cdecl note_use_multiplicity(SdsNodeCandidate *expression_or_null, void *owner_identity, int suppress_counting)
{
  SdsSourceRewriteUseCandidate *source_use; // [esp+Ch] [ebp-4h]

  if ( owner_identity )
  {
    source_use = find_rewrite_use(current_use_context, owner_identity, 1);
    set_expression_use(expression_or_null, source_use);
    if ( !suppress_counting )
    {
      ++source_use->multiplicity_24;
      source_use->phase_data_08 = (unsigned int)expression_or_null;
    }
  }
}
