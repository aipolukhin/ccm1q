/* 004516b0 bind_use_life (READ: a statement's use of an owner bound to a life: merge_record_binding by its related indices or statement_binding, then set_objref_life; the used-before-set warnings) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern int __cdecl ccm_template_diagnostic(char *Format, int) __asm__("FUN_00492fa0");
extern char str_uninitialized_intermediate[] __asm__("s_uninitialized_intermediate_%s_004a7944");
extern char opt_27 __asm__("DAT_004be667");
extern char opt_2d __asm__("DAT_004be66d");
extern int __cdecl push_diagnostic_position(int a1) __asm__("FUN_0041ba4c");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char ccm1q_ref_004a78f8 __asm__("DAT_004a78f8");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern BOOL warning_enabled(int, const char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern SdsSourceBindingCandidate *__cdecl merge_record_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index, const SdsBitmapChunkCandidate *incoming_owner_mask) __asm__("FUN_00451317");
extern SdsSourceBindingCandidate *__cdecl set_objref_life(void *context, void *owner_identity, SdsSourceBindingCandidate *selected_binding) __asm__("FUN_0045164b");
extern SdsSourceBindingCandidate *__cdecl statement_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index) __asm__("FUN_0045154a");
SdsSourceRewriteUseCandidate *__cdecl bind_use_life(_DWORD *context_handle, SdsSourceScopeOwnerCandidate *owner_identity) __asm__("FUN_004516b0");

SdsSourceRewriteUseCandidate *__cdecl bind_use_life(_DWORD *context_handle, SdsSourceScopeOwnerCandidate *owner_identity)
{
  SdsSourceRewriteUseCandidate *result; // eax
  int index_at; // [esp+Ch] [ebp-24h]
  int index_count; // [esp+10h] [ebp-20h]
  SdsBitmapChunkCandidate *record_bits; // [esp+14h] [ebp-1Ch]
  struct SdsSourceOwnerIndexChunkCandidate *index_chunk; // [esp+18h] [ebp-18h]
  SdsSourceVariableAnalysisCandidate *variable; // [esp+1Ch] [ebp-14h]
  SdsSourceBindingCandidate *record_binding; // [esp+20h] [ebp-10h]
  SdsSourceBindingCandidate *statement_life; // [esp+20h] [ebp-10h]
  SdsSourceRewriteUseCandidate *owner_use; // [esp+28h] [ebp-8h]

  result = (SdsSourceRewriteUseCandidate *)context_handle[4];
  if ( BYTE1(result->variant_binding_14) != 4 )
  {
    result = find_rewrite_use(context_handle, owner_identity, 0);
    owner_use = result;
    if ( result )
    {
      if ( result->routing_flag_20 - result->routing_flag_22 > 0 )
      {
        if ( !result->routing_flag_21 )
        {
          variable = (SdsSourceVariableAnalysisCandidate *)owner_identity->source_analysis_or_payload_24;
          if ( variable )
          {
            if ( ccm_source_lookup(variable, 0, 1)
              && (variable->flags_08 & 0x8400) == 0
              && variable->name_prefix_30[0] )
            {
              if ( (variable->flags_08 & 0x400000) != 0 )
              {
                if ( opt_27 && opt_2d )
                  ccm_template_diagnostic(str_uninitialized_intermediate, (int)variable->name_prefix_30);
              }
              else if ( warning_enabled(opt_19, &ccm1q_ref_004a78f8) )
              {
                push_diagnostic_position(*context_handle);
                report_warning_with_text(&ccm1q_ref_004a78f8, (int)variable->name_prefix_30);
                variable->flags_08 |= 0x8000u;
                pop_diagnostic_position();
              }
            }
          }
        }
        if ( owner_use->routing_flag_21 )
        {
          record_bits = bv_new(definition_set_bits, 0);
          for ( index_chunk = owner_use->record_indices_1c; index_chunk; index_chunk = index_chunk->next )
          {
            index_count = index_chunk->count;
            for ( index_at = 0; index_count > index_at; ++index_at )
              bv_set(record_bits, *(&index_chunk->first_owner_index_08 + index_at), 1);
          }
          record_binding = merge_record_binding(owner_identity, context_handle[6], record_bits);
          return (SdsSourceRewriteUseCandidate *)set_objref_life(context_handle, owner_identity, record_binding);
        }
        else
        {
          statement_life = statement_binding(owner_identity, context_handle[6]);
          return (SdsSourceRewriteUseCandidate *)set_objref_life(context_handle, owner_identity, statement_life);
        }
      }
    }
  }
  return result;
}
