/* 0042e94b cxx_note_addressed_symbol (READ: IDA. Checks an address operand, selects its matching declaration when needed, and marks or queues the addressed symbol.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char __cdecl report_message_0x12(char *) __asm__("FUN_0048f580");
extern char str_inappropriate_use_of_address_of_t[] __asm__("s_inappropriate_use_of_address_of_t_004a5928");
extern int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *) __asm__("FUN_0043aa66");
extern int current_block_scope __asm__("DAT_004be878");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *) __asm__("FUN_0042f5bd");
extern char __cdecl ccm_raw_template_message(char *) __asm__("FUN_0048e2a0");
extern char str_cannot_call_or_take_address_of[] __asm__("s_cannot_call_or_take_address_of_'_004a5964");
extern int __cdecl lib_strcmp(const char *, const char *) __asm__("_strcmp");
extern char str_main_symbol[] __asm__("DAT_004a595c");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_static_initializers __asm__("DAT_004bc474");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_cxaddr[] __asm__("s_cxaddr_004a598c");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *) __asm__("FUN_00485c39");
int __cdecl cxx_note_addressed_symbol(SdsNodeCandidate *expression, int unwrap_indirection) __asm__("FUN_0042e94b");

int __cdecl cxx_note_addressed_symbol(SdsNodeCandidate *expression, int unwrap_indirection)
{
  if ( unwrap_indirection )
  {
    if ( cxx_is_class_temporary(expression) && !current_block_scope )
      report_message_0x12(str_inappropriate_use_of_address_of_t);
    expression = cxx_find_indirection_operand(expression);
    if ( !expression )
      return 0;
    if ( expression->opcode != 9 && expression->opcode != 12 && expression->opcode != 13 )
      return 1;
  }
  SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)expression->value_or_left_1c;
  if ( derivation_has_kind16(&expression->type_header) )
    return 1;
  if ( (symbol->flags_08 & 0x40) != 0 && header_is_function(&symbol->type_header_18) )
  {
    if ( !lib_strcmp(symbol->name_prefix_30, str_main_symbol) )
      ccm_raw_template_message(str_cannot_call_or_take_address_of);
    return 1;
  }
  if ( symbol->record_class_14 == 'g' && (symbol->flags_08 & 0x400) == 0 )
  {
    if ( (symbol->flags_08 & 1) != 0 )
      append_symbol_to_block_list(symbol, &cxx_static_initializers);
    else
    {
      SdsNominalRecordCandidate *same_name = *cxx_symbol_hash_next_slot(symbol);
      while ( same_name && lib_strcmp(symbol->name_prefix_30, same_name->name_prefix_30) )
        same_name = *cxx_symbol_hash_next_slot(same_name);
      /* The symbol chain for this record class includes its declaration. */
      if ( same_name->record_class_14 != '`'
        || cxx_symbol_scope_id(same_name) != cxx_symbol_scope_id(symbol) )
      {
        ccm_template_error(str_cxaddr);
      }
      symbol = same_name;
      expression->value_or_left_1c = (unsigned int)symbol;
    }
  }
  if ( symbol->record_class_14 != 'b' )
    symbol->flags_08 |= 0x400;
  return 1;
}
