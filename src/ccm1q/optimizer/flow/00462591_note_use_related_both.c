/* 00462591 note_use_related_both (READ: the same with +0x23 counted too) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern void *current_use_context __asm__("DAT_004b8790");
extern void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use) __asm__("FUN_00461c06");
extern unsigned int __cdecl related_record_index(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00461afe");
extern SdsSourceOwnerIndexChunkCandidate *__cdecl add_related_index(SdsSourceUseRecordCandidate *source_use, unsigned int related_index) __asm__("FUN_00461a68");
void __cdecl note_use_related_both(SdsNodeCandidate *expression_or_null, SdsSourceScopeOwnerCandidate *owner_identity, int mode) __asm__("FUN_00462591");

void __cdecl note_use_related_both(SdsNodeCandidate *expression_or_null, SdsSourceScopeOwnerCandidate *owner_identity, int mode)
{
  unsigned int definition_index; // eax
  SdsSourceRewriteUseCandidate *source_use; // [esp+Ch] [ebp-8h]

  if ( owner_identity )
  {
    source_use = find_rewrite_use(current_use_context, owner_identity, 1);
    set_expression_use(expression_or_null, source_use);
    if ( !mode )
    {
      ++source_use->routing_flag_21;
      ++source_use->definition_then_use_count_23;
      source_use->phase_data_08 = (unsigned int)expression_or_null;
      definition_index = related_record_index(owner_identity);
      add_related_index(source_use, definition_index);
    }
  }
}
