/* Retargets symbol leaves in queued initializer or destructor expressions before emission. */
#include "compiler_abi.h"
#include "frontend_scope.h"
#include "symbol_kinds.h"
#include "compiler_operators.h"

extern SdsSymbol *current_function_symbol;
int lib_strcmp(const char *Str1, const char *Str2);
int *ccm_create_internal_symbol(int *, char *Source, char, int);
void cxx_rebind_initializer_symbols(SdsExpression *expression)
{
  SdsSymbol *symbol;
  int node_opcode;
  SdsSymbol *replacement;

  if ( expression )
  {
    node_opcode = (signed char)expression->opcode;
    if ( (backend_opcode_class_flags[node_opcode] & EXPR_CLASS_LEAF) != 0 )
    {
      if ( node_opcode == EXPR_VARIABLE )
      {
        symbol = (SdsSymbol *)expression->value_or_left;
        if ( (symbol->flags & SDS_SYMBOL_LOCAL_OBJECT) != 0 )
        {
          for ( replacement = current_function_symbol; replacement && lib_strcmp(replacement->name, symbol->name); replacement = replacement->next )
            ;
          if ( !replacement )
          {
            ccm_create_internal_symbol((int *)&replacement, symbol->name, SDS_SYMBOL_FRAME_OBJECT, 0);
            replacement->flags = SDS_SYMBOL_LOCAL_OBJECT | SDS_SYMBOL_HAS_TYPE_RECORD |
                                 SDS_SYMBOL_SUPPRESS_OUTPUT | SDS_SYMBOL_REFERENCED;
            replacement->flags |= symbol->flags & (SDS_SYMBOL_TEMPORARY | SDS_SYMBOL_ADDRESS_TAKEN);
            replacement->type_header = symbol->type_header;
            replacement->declaration_block_scope = (unsigned int)current_block_scope;
          }
          expression->value_or_left = (unsigned int)replacement;
        }
      }
    }
    else
    {
      cxx_rebind_initializer_symbols((SdsExpression *)expression->value_or_left);
      if ( (backend_opcode_class_flags[node_opcode] & EXPR_CLASS_UNARY) == 0 )
        cxx_rebind_initializer_symbols((SdsExpression *)expression->high_word_or_right);
      if ( node_opcode == EXPR_CONDITIONAL || node_opcode == EXPR_CONDITIONAL_EFFECTS )
        cxx_rebind_initializer_symbols((SdsExpression *)expression->flags_or_third);
    }
  }
}
