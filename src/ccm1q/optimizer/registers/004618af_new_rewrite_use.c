/* 004618af new_rewrite_use (READ: a rewrite use record from the free list DAT_004b8794 or allocate_rewrite_use, fields cleared) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b8794 __asm__("DAT_004b8794");
extern SdsSourceRewriteUseCandidate **__cdecl allocate_rewrite_use(SdsSourceRewriteUseCandidate **output) __asm__("FUN_00429d50");
SdsSourceRewriteUseCandidate *__cdecl new_rewrite_use() __asm__("FUN_004618af");

SdsSourceRewriteUseCandidate *__cdecl new_rewrite_use()
{
  SdsSourceRewriteUseCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsSourceRewriteUseCandidate *record; // [esp+10h] [ebp-4h]

  if ( ccm1q_ref_004b8794 )
  {
    output = (SdsSourceRewriteUseCandidate *)ccm1q_ref_004b8794;
    ccm1q_ref_004b8794 = *(_DWORD *)ccm1q_ref_004b8794;
  }
  else
  {
    allocate_rewrite_use(&output);
  }
  record = output;
  output->polymorphic_0c = 0;
  record->record_indices_1c = nullptr;
  record->routing_flag_20 = 0;
  record->routing_flag_21 = 0;
  record->routing_flag_22 = 0;
  record->definition_then_use_count_23 = 0;
  record->class_use_counter_25 = 0;
  record->class_definition_count_26 = 0;
  record->class_use_counter_27 = 0;
  record->multiplicity_24 = 0;
  record->owner_identity_10 = nullptr;
  record->variant_binding_14 = nullptr;
  record->invariant_binding_18 = nullptr;
  return output;
}
