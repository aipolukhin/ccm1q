/* 0042c318 cxx_make_static_initializer_guard (READ: IDA. Declares the static initializer guard symbol, emits its storage and returns the guard assignment expression.) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_init_004a579c[] __asm__("s_init:_004a579c");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern SdsNominalRecordCandidate *ccm1q_ref_004bdc34 __asm__("DAT_004bdc34");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
SdsNodeCandidate *__cdecl cxx_make_static_initializer_guard(SdsNominalRecordCandidate *object_record) __asm__("FUN_0042c318");

SdsNodeCandidate *__cdecl cxx_make_static_initializer_guard(SdsNominalRecordCandidate *object_record)
{
  unsigned int guard_alignment;
  SdsNodeCandidate *guard_expression;
  unsigned int guard_size;
  char *guard_label;
  SdsNodeCandidate *initialized_value;
  char *saved_identifier;
  SdsNominalRecordCandidate *guard_record;

  saved_identifier = backend_save_operand_text(&identifier_text);
  lib_strcpy(&identifier_text, str_init_004a579c);
  cxx_append_identifier_component(object_record->name_prefix_30);
  ccm_create_internal_symbol((int *)&ccm1q_ref_004bdc34, &identifier_text, 8, 0);
  guard_record = ccm1q_ref_004bdc34;
  ccm1q_ref_004bdc34->flags_08 |= 9u;
  copy_words8(&guard_record->type_header_18.kind_qualifiers, &shift_count_type);
  *nominal_record_label_slot(guard_record) = ccm_new_internal_name_id();
  guard_label = gensym(*nominal_record_label_slot(guard_record));
  guard_size = backend_type_size_bytes(&shift_count_type);
  guard_alignment = type_alignment(&shift_count_type);
  add_data_space(3u, 0, guard_alignment, guard_size, guard_label);
  ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
  initialized_value = make_int_constant(1u);
  guard_expression = make_symbol_value((SdsDerivationEntryCandidate *)ccm1q_ref_004bdc34, &shift_count_type, 0);
  return make_assignment(51, guard_expression, initialized_value);
}
