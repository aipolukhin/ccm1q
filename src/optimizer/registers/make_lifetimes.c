#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "cost_order.h"
#include "options_file.h"
#include "ir_action_codes.h"

extern char str_make_lifetimes[];
extern char str_make_lifetimes_inv[];
void make_lifetimes(SdsSourceFlowBlock *first_block)
{
  SdsSourceBinding *variant_binding;
  SdsSourceBinding *invariant_binding;
  unsigned char multiplicity;
  SdsSourceUseRecord *use;
  SdsSourceStatement *statement;
  int weight_or_dominator_rank;
  SdsSourceFlowBlock *block;

  enqueue_owner_bindings();
  for ( block = first_block; block; block = block->next )
  {
    weight_or_dominator_rank = block->weight_or_dominator_rank;
    if ( weight_or_dominator_rank )
      weight_or_dominator_rank *= (unsigned short)compiler_options.lifetime_weight_scale;
    if ( !weight_or_dominator_rank )
      weight_or_dominator_rank = 1;
    for ( statement = block->first_statement; statement; statement = statement->next )
    {
      if ( statement->next || statement->owner_block->branch_kind != SDS_BRANCH_JUMP_WITH_CONDITION )
      {
        for ( use = statement->first_use; use; use = use->next )
        {
          if ( !use->alias_class )
          {
            multiplicity = use->multiplicity;
            variant_binding = use->variant_binding;
            if ( variant_binding )
            {
              while ( variant_binding && variant_binding->redirect_binding )
                variant_binding = variant_binding->redirect_binding;
              if ( !variant_binding )
                report_internal_error(str_make_lifetimes);
              use->variant_binding = variant_binding;
              variant_binding->occurrence_count += multiplicity;
              variant_binding->weighted_occurrence_count += weight_or_dominator_rank * multiplicity;
            }
            invariant_binding = use->invariant_binding;
            if ( invariant_binding )
            {
              while ( invariant_binding && invariant_binding->redirect_binding )
                invariant_binding = invariant_binding->redirect_binding;
              if ( !invariant_binding )
                report_internal_error(str_make_lifetimes_inv);
              use->invariant_binding = invariant_binding;
              invariant_binding->occurrence_count += multiplicity;
              invariant_binding->weighted_occurrence_count += weight_or_dominator_rank * multiplicity;
            }
          }
        }
      }
    }
  }
}
