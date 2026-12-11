/* 0042b67a cxx_parse_default_argument (READ: IDA. Parses and converts a default argument under the default-expression diagnostic state and stores its node and scope marker.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int symbol_use_limit_active __asm__("DAT_004bd6d0");
extern char *symbol_use_limit_message __asm__("DAT_004bd6cc");
extern char str_illegal_use_of_auto_or_parameter[] __asm__("s_illegal_use_of_auto_or_parameter_004a53d8");
extern __int16 symbol_use_limit_position __asm__("DAT_004bd6d4");
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern SdsNodeCandidate *__cdecl parse_nested(int, int) __asm__("FUN_00440ca1");
extern int diagnostic_function_symbol __asm__("DAT_004be874");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int) __asm__("FUN_0040bcb5");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern void *__cdecl cxx_store_default_argument(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNameListBlock **, SdsNameListBlock **, int, int) __asm__("FUN_0042c6c2");
extern SdsNameListBlock *cxx_default_argument_fragments __asm__("DAT_004bd250");
extern SdsNameListBlock *cxx_default_argument_scope_markers __asm__("DAT_004bd244");
extern int default_argument_count __asm__("DAT_004bd248");
int __cdecl cxx_parse_default_argument(SdsNominalRecordCandidate *formal_parameter, int argument_position) __asm__("FUN_0042b67a");

int __cdecl cxx_parse_default_argument(SdsNominalRecordCandidate *formal_parameter, int argument_position)
{
  int saved_expression_mode;
  SdsNodeCandidate *expression;
  SdsNodeCandidate *converted_argument;
  SdsTypeHeaderCandidate parameter_type;
  SdsNominalRecordCandidate *declaration_tail;

  symbol_use_limit_active = 1;
  symbol_use_limit_message = str_illegal_use_of_auto_or_parameter;
  symbol_use_limit_position = -1;
  declaration_tail = internal_symbol_tail;
  expression = parse_nested(2, 0);
  saved_expression_mode = diagnostic_function_symbol;
  diagnostic_function_symbol = 0;
  copy_words8((_DWORD *)&parameter_type, (const _DWORD *)&formal_parameter->type_header_18);
  converted_argument = convert_for_assignment(&parameter_type, expression, argument_position);
  if ( derivation_has_kind8(&parameter_type) )
    converted_argument = make_indirection(converted_argument);
  if ( declaration_tail == formal_parameter )
    cxx_store_default_argument(
      (SdsNominalRecordCandidate *)converted_argument,
      formal_parameter,
      &cxx_default_argument_fragments,
      &cxx_default_argument_scope_markers,
      0,
      0);
  else
    cxx_store_default_argument(
      (SdsNominalRecordCandidate *)converted_argument,
      declaration_tail,
      &cxx_default_argument_fragments,
      &cxx_default_argument_scope_markers,
      formal_parameter->default_argument_slot_12,
      default_argument_count);
  diagnostic_function_symbol = saved_expression_mode;
  symbol_use_limit_active = 0;
  return saved_expression_mode;
}
