#include "compiler_abi.h"
#include "compiler_operators.h"

unsigned int item_tree(int);
int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
int header_is_pointer(SdsTypeHeader *type_header);
int is_foldable_leaf(int);
int foldable_constant_definition(int definition_item, int definition_reference)
{
  SdsExpression *assignment = (SdsExpression *)item_tree(definition_item);
  const SdsSourceUseRecord *definition = (const SdsSourceUseRecord *)definition_reference;
  const SdsSourceScopeOwner *owner = definition->owner_identity;
  if ( definition->alias_class )
    return 0;
  if ( !ccm_source_lookup(owner->source_analysis_or_payload, 0, 1) )
    return 0;
  if ( assignment )
  {
    if ( assignment->opcode == EXPR_ASSIGN )
    {
      SdsExpression *value = (SdsExpression *)assignment->high_word_or_right;
      if ( is_foldable_leaf((int)value) )
      {
        if ( !header_is_pointer(&value->type_header) || value->opcode != EXPR_CONSTANT )
          return 1;
      }
    }
  }
  return 0;
}
