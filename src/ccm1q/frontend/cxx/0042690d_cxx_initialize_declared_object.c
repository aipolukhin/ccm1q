/* 0042690d cxx_initialize_declared_object (READ: IDA. Builds constructor expressions for an object declaration and calls the destruction bookkeeping for its scope.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type) __asm__("FUN_0042f862");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_address_of(SdsNodeCandidate *) __asm__("FUN_0048b16c");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_0042fe77");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeaderCandidate *array_type, int construction_mode) __asm__("FUN_0042783e");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree) __asm__("FUN_00414a34");
extern int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base) __asm__("FUN_0042fd14");
extern SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree) __asm__("FUN_00414c62");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, int constructor_mode) __asm__("FUN_00427d8e");
extern SdsNameListBlock *initializer_pending_count __asm__("DAT_004bd624");
extern SdsCompilerActionCandidate *__cdecl add_or_note_expression(int) __asm__("FUN_0042bf31");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern SdsNominalRecordCandidate *initializer_symbol __asm__("DAT_004bd630");
extern int initializer_aggregate __asm__("DAT_004bdc38");
extern void finish_initializer() __asm__("FUN_0042d2bb");
extern int __cdecl cxx_queue_declared_object_destructor(SdsNominalRecordCandidate *, int) __asm__("FUN_0043b7fe");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type) __asm__("FUN_0042f697");
extern _DWORD __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
int __cdecl cxx_initialize_declared_object(SdsNominalRecordCandidate *declared_record, int scope_kind) __asm__("FUN_0042690d");

int __cdecl cxx_initialize_declared_object(SdsNominalRecordCandidate *declared_record, int scope_kind)
{
  int cleanup_result;
  SdsNodeCandidate *variable_node;
  SdsNodeCandidate *symbol_node;
  SdsNodeCandidate *empty_virtual_base_mode;
  SdsNodeCandidate *constructor_call;
  int recorded_call;
  SdsNominalRecordCandidate *saved_current_class;
  BOOL construction_or_destruction;
  SdsNodeCandidate *argument_tree;
  SdsNodeCandidate *constructor_expression;
  SdsTypeHeaderCandidate type_header;
  SdsTypeHeaderCandidate *object_type;
  SdsNominalRecordCandidate *descriptor;
  SdsNominalRecordCandidate *member_record;

  copy_words8((_DWORD *)&type_header, (const _DWORD *)&declared_record->type_header_18);
  saved_current_class = cxx_current_class;
  /* At depth zero the original reads the lookup header word itself. */
  if ( !cxx_current_class && cxx_explicit_scope && name_lookup_cache.depth >= 0 )
    cxx_current_class = name_lookup_cache.depth
      ? name_lookup_cache.scopes[name_lookup_cache.depth - 1]
      : (SdsNominalRecordCandidate *)((unsigned int)name_lookup_cache.reserved << 16);
  if ( cxx_is_constructed_aggregate(&type_header) || cxx_is_array_of_constructed_type(&type_header) )
  {
    if ( type_base_code_is_768(&type_header) )
      descriptor = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor(&type_header);
    else
      descriptor = (SdsNominalRecordCandidate *)struct_descriptor(&type_header);
    if ( declared_record->record_class_14 == 96 )
    {
      variable_node = make_variable_node((int)declared_record);
      object_type = (SdsTypeHeaderCandidate *)make_address_of(variable_node);
    }
    else
    {
      symbol_node = make_symbol_value((SdsDerivationEntryCandidate *)declared_record, &type_header, 0);
      object_type = (SdsTypeHeaderCandidate *)make_address_of_function((int)symbol_node);
    }
    if ( ccm_qualifier_test(&type_header, 0xC0u, 3u) )
    {
      clear_qualifiers(&type_header, 192, 3);
      make_pointer_type(&type_header, object_type);
    }
    if ( type_base_code_is_768(&type_header) )
    {
      member_record = first_constructor_record(descriptor);
      if ( member_record )
        cxx_check_member_access(member_record, 0, descriptor, nullptr, 0, nullptr, 0);
      constructor_expression = (SdsNodeCandidate *)cxx_default_construct_array((int)object_type, &type_header, 0);
    }
    else
    {
      member_record = first_constructor_record(descriptor);
      if ( member_record )
      {
        cxx_check_member_access(member_record, 0, descriptor, nullptr, 0, nullptr, 0);
        argument_tree = nullptr;
        if ( cxx_has_virtual_base(descriptor) )
        {
          empty_virtual_base_mode = make_int_constant(0);
          argument_tree = cxx_prepend_call_argument((unsigned int)empty_virtual_base_mode, 0);
        }
        constructor_call = cxx_call_with_implicit_object(member_record, (SdsNodeCandidate *)object_type, argument_tree);
        recorded_call = check_const_assignments((int)constructor_call);
        constructor_expression = effects_of(recorded_call);
      }
      else
      {
        constructor_expression = cxx_synthesize_default_constructor(descriptor, (SdsNodeCandidate *)object_type, 0);
      }
    }
    initializer_pending_count = nullptr;
    if ( constructor_expression )
    {
      if ( declared_record->record_class_14 == 96 )
      {
        add_or_note_expression((int)constructor_expression);
        declared_record->flags_08 |= 2u;
      }
      else if ( scope_kind == 1 )
      {
        append_symbol_to_block_list((SdsNominalRecordCandidate *)constructor_expression, &cxx_static_constructor_list);
      }
      else
      {
        initializer_symbol = declared_record;
        append_symbol_to_block_list((SdsNominalRecordCandidate *)constructor_expression, &initializer_pending_count);
        initializer_aggregate = 0;
        finish_initializer();
      }
    }
    construction_or_destruction = cxx_queue_declared_object_destructor((SdsNominalRecordCandidate *)declared_record, scope_kind) || constructor_expression;
    cxx_current_class = saved_current_class;
    return construction_or_destruction;
  }
  else
  {
    initializer_pending_count = nullptr;
    cleanup_result = cxx_queue_declared_object_destructor((SdsNominalRecordCandidate *)declared_record, scope_kind);
    cxx_current_class = saved_current_class;
  }
  return cleanup_result;
}
