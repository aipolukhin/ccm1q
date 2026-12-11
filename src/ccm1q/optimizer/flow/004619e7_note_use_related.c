/* 004619e7 note_use_related (READ: the current handle's use of an owner with its related index) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern void *current_use_context __asm__("DAT_004b8790");
extern void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use) __asm__("FUN_00461c06");
extern unsigned int __cdecl related_record_index(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00461afe");
extern SdsSourceOwnerIndexChunkCandidate *__cdecl add_related_index(SdsSourceUseRecordCandidate *source_use, unsigned int related_index) __asm__("FUN_00461a68");
void __cdecl note_use_related(SdsNodeCandidate *expression, SdsSourceScopeOwnerCandidate *owner_or_null, unsigned int mode) __asm__("FUN_004619e7");

void __cdecl note_use_related(SdsNodeCandidate *expression, SdsSourceScopeOwnerCandidate *owner_or_null, unsigned int mode)
{
  unsigned int definition_index; // eax
  SdsSourceRewriteUseCandidate *source_use; // [esp+10h] [ebp-4h]

  if ( owner_or_null )
  {
    source_use = find_rewrite_use(current_use_context, owner_or_null, 1);
    set_expression_use(expression, source_use);
    if ( !mode )
    {
      source_use->phase_data_08 = (unsigned int)expression;
      ++source_use->routing_flag_21;
      definition_index = related_record_index(owner_or_null);
      add_related_index(source_use, definition_index);
    }
  }
}
