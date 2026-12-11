/* 0042e775 cxx_check_member_function_address (READ: IDA. Checks how a member function address is used, resolves its qualified symbol and queues that symbol. All callers discard EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_cannot_use_static_member_funct[] __asm__("s_%scannot_use_static_member_funct_004a58a0");
extern char str_cannot_take_address_of_destruc[] __asm__("s_%scannot_take_address_of_destruc_004a58cc");
extern char str_cannot_use_nonstatic_member_fu[] __asm__("s_%scannot_use_nonstatic_member_fu_004a58f0");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *) __asm__("FUN_0042f5bd");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_cxxfptr[] __asm__("s_cxxfptr_004a5920");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
extern void *__cdecl cxx_push_class_scope(void *, SdsNominalRecordCandidate *) __asm__("FUN_0042efbb");
extern SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *, SdsClassLookupState *) __asm__("FUN_00414cfe");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern __int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *) __asm__("FUN_0044cd96");
void __cdecl cxx_check_member_function_address(SdsNodeCandidate *function_expression, int argument_index, int address_mode) __asm__("FUN_0042e775");

void __cdecl cxx_check_member_function_address(SdsNodeCandidate *function_expression, int argument_index, int address_mode)
{
  SdsTypeHeaderCandidate *function_type = &function_expression->type_header;
  SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)function_expression->value_or_left_1c;
  if ( address_mode == 1 || (address_mode == -1 && derivation_has_kind16(function_type)) )
  {
    if ( address_mode != -1 && (symbol->flags_08 & 0x2000000) != 0 )
    {
      report_error_with_text(str_cannot_use_static_member_funct, (int)diagnostic_context_text(argument_index));
      return;
    }
    if ( (symbol->flags_06 & 8) != 0 )
      report_error_with_text(str_cannot_take_address_of_destruc, (int)diagnostic_context_text(argument_index));
  }
  else if ( !address_mode && symbol->record_class_14 == 'b' && (symbol->flags_08 & 0x2000000) == 0 )
  {
    report_error_with_text(str_cannot_use_nonstatic_member_fu, (int)diagnostic_context_text(argument_index));
    return;
  }

  if ( symbol->record_class_14 == 'b' )
  {
    SdsTypeHeaderCandidate owner_type;
    copy_words8((unsigned int *)&owner_type, (const unsigned int *)function_type);
    if ( !derivation_has_kind16(&owner_type) )
    {
      if ( owner_type.derivation_index <= 0 )
        ccm_template_error(str_cxxfptr);
      else
      {
        --owner_type.derivation_index;
        if ( !derivation_has_kind16(&owner_type) )
          ccm_template_error(str_cxxfptr);
      }
    }
    SdsClassLookupState lookup_state;
    lookup_state.depth = 0;
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)ccm_function_descriptor(&owner_type);
    cxx_push_class_scope(&lookup_state, owner);
    SdsNominalRecordCandidate *qualified_symbol = cxx_find_or_declare_qualified_method(symbol, &lookup_state);
    if ( (symbol->flags_08 & 0x2000000) != 0 )
    {
      function_expression->value_or_left_1c = (unsigned int)qualified_symbol;
      make_pointer_type(&qualified_symbol->type_header_18, function_type);
    }
    symbol = qualified_symbol;
  }
  queue_cxx_static_initializer(symbol);
}
