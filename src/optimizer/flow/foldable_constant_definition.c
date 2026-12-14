#include "compiler_abi.h"
#include "fold_analysis.h"
#include "flow_blocks.h"
#include "type_queries.h"
#include "compiler_operators.h"

int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
int foldable_constant_definition(const SdsSourceStatement *statement,
                                 const SdsSourceUseRecord *definition)
{
  const SdsExpression *assignment = item_tree(statement);
  const SdsSourceScopeOwner *owner = definition->owner_identity;
  if ( definition->alias_class )
    return 0;
  if ( !ccm_source_lookup(owner->source_analysis_or_payload, 0, 1) )
    return 0;
  if ( assignment )
  {
    if ( assignment->opcode == EXPR_ASSIGN )
    {
      const SdsExpression *value = assignment->right_operand;
      if ( is_foldable_leaf(value) )
      {
        if ( !header_is_pointer(&value->type_header) || value->opcode != EXPR_CONSTANT )
          return 1;
      }
    }
  }
  return 0;
}
