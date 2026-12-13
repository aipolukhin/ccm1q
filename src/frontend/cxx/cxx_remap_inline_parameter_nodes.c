/* Replaces matching symbol leaves using the opcode shape table to visit children. Only the mutation is observable through the original return chain. */
#include "compiler_abi.h"
#include "compiler_operators.h"
void __cdecl cxx_remap_inline_parameter_nodes(SdsExpression *node, SdsSymbol *const *old_parameters, SdsSymbol *const *new_parameters, int count);

 

void __cdecl cxx_remap_inline_parameter_nodes(SdsExpression *node, SdsSymbol *const *old_parameters, SdsSymbol *const *new_parameters, int count)
{
  if ( !node )
    return;

  int opcode = (signed char)node->opcode;
  if ( opcode == EXPR_VARIABLE )
  {
    for ( int index = 0; index < count; ++index )
    {
      if ( node->value_or_left == (unsigned int)old_parameters[index] )
      {
        node->value_or_left = (unsigned int)new_parameters[index];
        break;
      }
    }
  }
  if ( backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF )
    return;
  cxx_remap_inline_parameter_nodes((SdsExpression *)node->value_or_left, old_parameters, new_parameters, count);
  if ( backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY )
    return;
  cxx_remap_inline_parameter_nodes((SdsExpression *)node->high_word_or_right, old_parameters, new_parameters, count);
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    cxx_remap_inline_parameter_nodes((SdsExpression *)node->flags_or_third, old_parameters, new_parameters, count);
}
