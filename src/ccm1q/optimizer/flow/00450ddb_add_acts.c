/* 00450ddb add_acts (BINARY_TAG: string add_acts) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl new_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int raw_context, int list_selector) __asm__("FUN_004048f4");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_add_acts[] __asm__("s_add_acts_004a78e8");
void __cdecl add_acts(SdsSourceScopeOwnerCandidate *owner, SdsSourceStatementCandidate *first, SdsSourceStatementCandidate *inclusive_last) __asm__("FUN_00450ddb");

void __cdecl add_acts(
        SdsSourceScopeOwnerCandidate *owner,
        SdsSourceStatementCandidate *first,
        SdsSourceStatementCandidate *inclusive_last)
{
  SdsSourceRewriteUseCandidate *statement_use; // [esp+Ch] [ebp-18h]
  SdsBitmapChunkCandidate *statement_bits; // [esp+14h] [ebp-10h]
  SdsSourceStatementCandidate *acts_statement; // [esp+18h] [ebp-Ch]
  struct SdsSourceBindingCandidate *binding; // [esp+1Ch] [ebp-8h]

  if ( first )
  {
    binding = owner->second_binding_5c;
    if ( !binding )
      binding = new_binding_at(owner, first->statement_index_18, 0);
    statement_bits = binding->statement_index_bitmap_2c;
    if ( !statement_bits )
    {
      statement_bits = bv_new(statement_count, 0);
      binding->statement_index_bitmap_2c = statement_bits;
    }
    if ( inclusive_last )
      inclusive_last = inclusive_last->next_04;
    for ( acts_statement = first;
          acts_statement && acts_statement != inclusive_last;
          acts_statement = acts_statement->next_04 )
    {
      bv_set(statement_bits, acts_statement->statement_index_18, 1);
      ++binding->unsigned_cost_tie_28;
      statement_use = find_rewrite_use(acts_statement, owner, 0);
      if ( statement_use )
      {
        if ( statement_use->invariant_binding_18 )
          ccm_template_error(str_add_acts);
        statement_use->invariant_binding_18 = binding;
      }
    }
  }
}
