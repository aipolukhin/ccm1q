#include "compiler_abi.h"
extern int ccm1q_ref_rewrite_use_free_list_storage;
extern SdsSourceRewriteUse **__cdecl allocate_rewrite_use(SdsSourceRewriteUse **output);
SdsSourceRewriteUse *__cdecl new_rewrite_use();

SdsSourceRewriteUse *__cdecl new_rewrite_use()
{
  SdsSourceRewriteUse *output;
  SdsSourceRewriteUse *record;

  if ( ccm1q_ref_rewrite_use_free_list_storage )
  {
    output = (SdsSourceRewriteUse *)ccm1q_ref_rewrite_use_free_list_storage;
    ccm1q_ref_rewrite_use_free_list_storage = *(unsigned int *)ccm1q_ref_rewrite_use_free_list_storage;
  }
  else
  {
    allocate_rewrite_use(&output);
  }
  record = output;
  output->alias_class = 0;
  record->record_indices = 0;
  record->use_count = 0;
  record->definition_count = 0;
  record->use_then_definition_count = 0;
  record->definition_then_use_count = 0;
  record->alias_use_count = 0;
  record->alias_definition_count = 0;
  record->implicit_alias_definition_count = 0;
  record->multiplicity = 0;
  record->owner_identity = 0;
  record->variant_binding = 0;
  record->invariant_binding = 0;
  return output;
}
