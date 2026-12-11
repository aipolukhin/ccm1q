/* 0048d477 cxx_append_vtable_initializer (READ: IDA. Finds the table symbol and adds an assignment of its address to the class virtual table pointer.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0048c740");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_vtp_set[] __asm__("s_vtp_set_004b5254");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char str_vtbl[] __asm__("s_:vtbl_004a3fb0");
extern SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table() __asm__("FUN_0047f742");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_deferred_definitions __asm__("DAT_004bc46c");
extern SdsNominalRecordCandidate *__cdecl cxx_find_unmarked_nonpure_virtual(SdsNominalRecordCandidate *class_record) __asm__("FUN_0048c8b7");
extern int __cdecl symbol_list_contains(const SdsNominalRecordCandidate *, SdsNameListBlock *const *) __asm__("FUN_00432207");
extern SdsNominalRecordCandidate *__cdecl cxx_get_or_declare_vtable_symbol(SdsNominalRecordCandidate *class_record, int look_up_in_class_scope, const SdsTypeHeaderCandidate *table_type) __asm__("FUN_0048e08a");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern int __cdecl cxx_vtable_pointer_offset(SdsNominalRecordCandidate *record) __asm__("FUN_0048c7cb");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *a1) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_adjust_member_object(SdsNodeCandidate *, unsigned int *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0045b736");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
int __cdecl cxx_append_vtable_initializer(SdsNominalRecordCandidate *table_owner, SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate *base_subobject, SdsNodeCandidate *object_expression, SdsNodeCandidate **assignments) __asm__("FUN_0048d477");

int __cdecl cxx_append_vtable_initializer(
        SdsNominalRecordCandidate *table_owner,
        SdsNominalRecordCandidate *class_record,
        SdsNominalRecordCandidate *base_subobject,
        SdsNodeCandidate *object_expression,
        SdsNodeCandidate **assignments)
{
  SdsNominalRecordCandidate *base_class;
  SdsNodeCandidate *table_value;
  SdsNodeCandidate *offset_argument_pair;
  SdsNodeCandidate *table_pointer_member;
  SdsNodeCandidate *table_address;
  size_t class_name_length;
  SdsTypeHeaderCandidate destination;
  SdsDerivationEntryCandidate *table_symbol;
  unsigned int byte_offset;
  SdsTypeHeaderCandidate source;
  SdsNodeCandidate *first;
  SdsNominalRecordCandidate *virtual_method;
  SdsNominalRecordCandidate *cursor;

  if ( cxx_find_vtable_pointer(class_record) )
    goto find_virtual_method;
  cursor = next_base_class_record(class_record);
  if ( !cursor )
    ccm_template_error(str_vtp_set);
  base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&cursor->type_header_18);
  if ( cxx_append_vtable_initializer(table_owner, base_class, cursor, object_expression, assignments) )
    return 1;
find_virtual_method:
  cursor = class_record;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 != 'b' )
      return 0;
    virtual_method = cursor;
  }
  while ( !header_is_function(&cursor->type_header_18) || (virtual_method->flags_06 & 1) == 0 );
  class_name_length = lib_strlen(identifier_text);
  cxx_append_identifier_component(str_vtbl);
  source.kind_qualifiers = 1;
  source.derivation_count = 2;
  source.derivation_index = -4;
  source.derivation_table = cxx_default_function_derivation_table();
  if ( (table_owner->flags_08 & 0x8000) != 0
    && !cxx_find_unmarked_nonpure_virtual(table_owner)
    && !symbol_list_contains(table_owner, &cxx_deferred_definitions) )
  {
    append_symbol_to_block_list(table_owner, &cxx_deferred_definitions);
  }
  table_symbol = (SdsDerivationEntryCandidate *)cxx_get_or_declare_vtable_symbol(table_owner, 0, &source);
  identifier_text[class_name_length] = 0;
  table_value = make_symbol_value(table_symbol, &source, 0);
  table_address = make_address_of_function((int)table_value);
  byte_offset = cxx_vtable_pointer_offset(class_record);
  first = cxx_copy_stable_object_expression((_DWORD *)object_expression);
  if ( base_subobject )
    first = (SdsNodeCandidate *)cxx_adjust_member_object(first, &byte_offset, table_owner, base_subobject);
  make_pointer_type(&source, &destination);
  offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(first, byte_offset, &destination);
  table_pointer_member = make_indirection(offset_argument_pair);
  first = make_assignment(51, table_pointer_member, table_address);
  if ( *assignments )
    *assignments = ccm1q_construct_49_50(49, *assignments, first);
  else
    *assignments = first;
  return 1;
}
