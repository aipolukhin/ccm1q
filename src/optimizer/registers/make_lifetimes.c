#include "compiler_abi.h"
#include "options_file.h"
extern int enqueue_owner_bindings();
extern int __cdecl ccm_template_error(char *Source);
extern char str_make_lifetimes[];
extern char str_make_lifetimes_inv[];
int __cdecl make_lifetimes(SdsSourceFlowBlock *first_block);

int __cdecl make_lifetimes(SdsSourceFlowBlock *first_block)
{
  int result;
  SdsSourceBinding *variant_binding;
  SdsSourceBinding *invariant_binding;
  unsigned char multiplicity;
  SdsSourceUseRecord *k;
  SdsSourceStatement *j;
  int weight_or_dominator_rank;
  SdsSourceFlowBlock *i;

  enqueue_owner_bindings();
  result = (int)first_block;
  for ( i = first_block; i; i = i->next )
  {
    weight_or_dominator_rank = i->weight_or_dominator_rank;
    if ( weight_or_dominator_rank )
      weight_or_dominator_rank *= (unsigned short)compiler_options.lifetime_weight_scale;
    if ( !weight_or_dominator_rank )
      weight_or_dominator_rank = 1;
    for ( j = i->first_statement; j; j = j->next )
    {
      if ( j->next || *((unsigned char *)j->owner_block + 36) != 7 )
      {
        for ( k = j->first_use; k; k = k->next )
        {
          if ( !k->alias_class )
          {
            multiplicity = k->multiplicity;
            variant_binding = k->variant_binding;
            if ( variant_binding )
            {
              while ( variant_binding && variant_binding->redirect_binding )
                variant_binding = variant_binding->redirect_binding;
              if ( !variant_binding )
                ccm_template_error(str_make_lifetimes);
              k->variant_binding = variant_binding;
              variant_binding->occurrence_count += multiplicity;
              variant_binding->weighted_occurrence_count += weight_or_dominator_rank * multiplicity;
            }
            invariant_binding = k->invariant_binding;
            if ( invariant_binding )
            {
              while ( invariant_binding && invariant_binding->redirect_binding )
                invariant_binding = invariant_binding->redirect_binding;
              if ( !invariant_binding )
                ccm_template_error(str_make_lifetimes_inv);
              k->invariant_binding = invariant_binding;
              invariant_binding->occurrence_count += multiplicity;
              invariant_binding->weighted_occurrence_count += weight_or_dominator_rank * multiplicity;
            }
          }
        }
      }
    }
    result = (int)i->next;
  }
  return result;
}
