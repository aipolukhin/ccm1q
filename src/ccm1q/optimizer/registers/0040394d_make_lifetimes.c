/* 0040394d make_lifetimes (BINARY_PREFIX: strings make_lifetimes - ...) */
#include "ccm1q_raw.h"
extern int enqueue_owner_bindings() __asm__("FUN_00403b85");
extern __int16 opt_0a __asm__("DAT_004be64a");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_make_lifetimes[] __asm__("s_make_lifetimes_004a1500");
extern char str_make_lifetimes_inv[] __asm__("s_make_lifetimes_-_inv_004a1510");
int __cdecl make_lifetimes(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0040394d");

int __cdecl make_lifetimes(SdsSourceFlowBlockCandidate *first_block)
{
  int result; // eax
  SdsSourceBindingCandidate *variant_binding_14; // [esp+14h] [ebp-20h]
  SdsSourceBindingCandidate *invariant_binding_18; // [esp+14h] [ebp-20h]
  unsigned __int8 multiplicity_24; // [esp+18h] [ebp-1Ch]
  SdsSourceUseRecordCandidate *k; // [esp+20h] [ebp-14h]
  SdsSourceStatementCandidate *j; // [esp+28h] [ebp-Ch]
  int weighted_count_or_ancestor_rank_8c; // [esp+2Ch] [ebp-8h]
  SdsSourceFlowBlockCandidate *i; // [esp+30h] [ebp-4h]

  enqueue_owner_bindings();
  result = (int)first_block;
  for ( i = first_block; i; i = i->next )
  {
    weighted_count_or_ancestor_rank_8c = i->weighted_count_or_ancestor_rank_8c;
    if ( weighted_count_or_ancestor_rank_8c )
      weighted_count_or_ancestor_rank_8c *= (unsigned __int16)opt_0a;
    if ( !weighted_count_or_ancestor_rank_8c )
      weighted_count_or_ancestor_rank_8c = 1;
    for ( j = i->statement_head_18; j; j = j->next_04 )
    {
      if ( j->next_04 || *((_BYTE *)j->block_candidate_0c + 36) != 7 )
      {
        for ( k = j->use_head_1c; k; k = k->next )
        {
          if ( !k->polymorphic_0c )
          {
            multiplicity_24 = k->multiplicity_24;
            variant_binding_14 = k->variant_binding_14;
            if ( variant_binding_14 )
            {
              while ( variant_binding_14 && variant_binding_14->redirect_binding_20 )
                variant_binding_14 = variant_binding_14->redirect_binding_20;
              if ( !variant_binding_14 )
                ccm_template_error(str_make_lifetimes);
              k->variant_binding_14 = variant_binding_14;
              variant_binding_14->cost_count_38 += multiplicity_24;
              variant_binding_14->cost_count_3c += weighted_count_or_ancestor_rank_8c * multiplicity_24;
            }
            invariant_binding_18 = k->invariant_binding_18;
            if ( invariant_binding_18 )
            {
              while ( invariant_binding_18 && invariant_binding_18->redirect_binding_20 )
                invariant_binding_18 = invariant_binding_18->redirect_binding_20;
              if ( !invariant_binding_18 )
                ccm_template_error(str_make_lifetimes_inv);
              k->invariant_binding_18 = invariant_binding_18;
              invariant_binding_18->cost_count_38 += multiplicity_24;
              invariant_binding_18->cost_count_3c += weighted_count_or_ancestor_rank_8c * multiplicity_24;
            }
          }
        }
      }
    }
    result = (int)i->next;
  }
  return result;
}
