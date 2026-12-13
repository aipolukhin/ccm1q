/* Checks an address operand, selects its matching declaration when needed, and marks or queues the addressed symbol. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern char __cdecl report_message_0x12(char *);
extern char str_inappropriate_use_of_address_of_t[];
extern int __cdecl cxx_is_class_temporary(const SdsExpression *);
extern int current_block_scope;
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *);
extern char __cdecl ccm_raw_template_message(char *);
extern char str_cannot_call_or_take_address_of[];
extern int __cdecl lib_strcmp(const char *, const char *);
extern char str_main_symbol[];
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
extern SdsNameListBlock *cxx_static_initializers;
extern char __cdecl ccm_template_error(char *);
extern char str_cxaddr[];
extern int __cdecl header_is_function(SdsTypeHeader *);
int __cdecl cxx_note_addressed_symbol(SdsExpression *expression, int unwrap_indirection);

int __cdecl cxx_note_addressed_symbol(SdsExpression *expression, int unwrap_indirection)
{
  if ( unwrap_indirection )
  {
    if ( cxx_is_class_temporary(expression) && !current_block_scope )
      report_message_0x12(str_inappropriate_use_of_address_of_t);
    expression = cxx_find_indirection_operand(expression);
    if ( !expression )
      return 0;
    if ( expression->opcode != EXPR_VARIABLE && expression->opcode != EXPR_SYMBOL && expression->opcode != EXPR_PC_RELATIVE_SYMBOL )
      return 1;
  }
  SdsSymbol *symbol = (SdsSymbol *)expression->value_or_left;
  if ( derivation_has_kind16(&expression->type_header) )
    return 1;
  if ( (symbol->flags & 0x40) != 0 && header_is_function(&symbol->type_header) )
  {
    if ( !lib_strcmp(symbol->name, str_main_symbol) )
      ccm_raw_template_message(str_cannot_call_or_take_address_of);
    return 1;
  }
  if ( symbol->record_class == SDS_SYMBOL_INTEGRAL_CONSTANT && (symbol->flags & 0x400) == 0 )
  {
    if ( (symbol->flags & 1) != 0 )
      append_symbol_to_block_list(symbol, &cxx_static_initializers);
    else
    {
      SdsSymbol *same_name = *cxx_symbol_hash_next_slot(symbol);
      while ( same_name && lib_strcmp(symbol->name, same_name->name) )
        same_name = *cxx_symbol_hash_next_slot(same_name);
      /* The symbol chain for this record class includes its declaration. */
      if ( same_name->record_class != SDS_SYMBOL_FRAME_OBJECT
        || cxx_symbol_scope_id(same_name) != cxx_symbol_scope_id(symbol) )
      {
        ccm_template_error(str_cxaddr);
      }
      symbol = same_name;
      expression->value_or_left = (unsigned int)symbol;
    }
  }
  if ( symbol->record_class != SDS_SYMBOL_MEMBER )
    symbol->flags |= 0x400;
  return 1;
}
