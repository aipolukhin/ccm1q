/* Retargets symbol leaves in queued initializer or destructor expressions before emission. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "compiler_operators.h"
extern SdsSymbol *current_function_symbol;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int current_block_scope;
void __cdecl cxx_rebind_initializer_symbols(SdsExpression *expression);

void __cdecl cxx_rebind_initializer_symbols(SdsExpression *expression)
{
  int symbol_address;
  unsigned int *replacement_words;
  int node_opcode;
  int replacement_symbol;

  if ( expression )
  {
    node_opcode = (signed char)expression->opcode;
    if ( (backend_opcode_class_flags[node_opcode] & EXPR_CLASS_LEAF) != 0 )
    {
      if ( node_opcode == EXPR_VARIABLE )
      {
        symbol_address = expression->value_or_left;
        if ( (*(unsigned int *)(symbol_address + 8) & 0x100) != 0 )
        {
          for ( replacement_symbol = (int)current_function_symbol; replacement_symbol && lib_strcmp((const char *)(replacement_symbol + 48), (const char *)(symbol_address + 48)); replacement_symbol = *(unsigned int *)replacement_symbol )
            ;
          if ( !replacement_symbol )
          {
            ccm_create_internal_symbol(&replacement_symbol, (char *)(symbol_address + 48), SDS_SYMBOL_FRAME_OBJECT, 0);
            replacement_words = (unsigned int *)replacement_symbol;
            *(unsigned int *)(replacement_symbol + 8) = 330;
            replacement_words[2] |= *(unsigned int *)(symbol_address + 8) & 0x400400;
            copy_words8(replacement_words + 6, (const unsigned int *)(symbol_address + 24));
            replacement_words[11] = current_block_scope;
          }
          expression->value_or_left = replacement_symbol;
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
