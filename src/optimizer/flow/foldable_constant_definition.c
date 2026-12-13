#include "compiler_abi.h"
extern unsigned int item_tree(int);
extern int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern int header_is_pointer(SdsTypeHeader *type_header);
extern int is_foldable_leaf(int);
int foldable_constant_definition(int definition_item, int definition_reference)
{
  int assignment_node;
  SdsTypeHeader *type_header;

  assignment_node = item_tree(definition_item);
  if ( *(unsigned int *)(definition_reference + 12) )
    return 0;
  if ( !ccm_source_lookup(*(SdsSourceVariableAnalysis **)(*(unsigned int *)(definition_reference + 16) + 36), 0, 1) )
    return 0;
  if ( assignment_node )
  {
    if ( *(unsigned char *)(assignment_node + 10) == 51 )
    {
      type_header = *(SdsTypeHeader **)(assignment_node + 32);
      if ( is_foldable_leaf((int)type_header) )
      {
        if ( !header_is_pointer(type_header) || CCM1Q_LOW_U8(type_header[1].derivation_index) != 8 )
          return 1;
      }
    }
  }
  return 0;
}
