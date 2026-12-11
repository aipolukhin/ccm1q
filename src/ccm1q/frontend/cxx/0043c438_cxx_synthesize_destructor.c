/* 0043c438 cxx_synthesize_destructor (READ: IDA. Builds the sequence of member and base destructor calls and optional deallocation.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern _DWORD __cdecl cxx_build_subobject_destructor(SdsTypeHeaderCandidate *source, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *base_record, int, int *, int) __asm__("FUN_0043c84f");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type) __asm__("FUN_0043a8b0");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *a1) __asm__("FUN_0042c2b1");
extern _DWORD __cdecl cxx_call_operator_delete(SdsNodeCandidate *node, SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004608a2");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, char destructor_flags, BOOL call_existing_destructor, _DWORD *cleanup_flags) __asm__("FUN_0043c438");

SdsNodeCandidate *__cdecl cxx_synthesize_destructor(
        SdsNominalRecordCandidate *descriptor,
        SdsNodeCandidate *object_expression,
        char destructor_flags,
        BOOL call_existing_destructor,
        _DWORD *cleanup_flags)
{
  SdsNodeCandidate *stabilization_destination;
  SdsNominalRecordCandidate *virtual_base_cleanup;
  SdsNominalRecordCandidate *base_cleanup;
  SdsNominalRecordCandidate *member_cleanup;
  SdsNodeCandidate *stable_object;
  int deallocation;
  SdsNodeCandidate *zero_constant;
  SdsNodeCandidate *cleanup_value;
  SdsNodeCandidate *null_cleanup_value;
  SdsNameListBlock *i;
  SdsNameListBlock *head;
  int j;
  SdsNodeCandidate *node;
  SdsNameListBlock *cleanup_block;
  SdsNominalRecordCandidate *member;
  int accumulated_cleanup_flags;
  SdsNominalRecordCandidate *cursor;
  SdsNodeCandidate *stabilize_object;

  accumulated_cleanup_flags = 0;
  head = nullptr;
  stabilize_object = nullptr;
  if ( has_side_effects((int)object_expression) )
  {
    node = make_temporary(&object_expression->type_header);
    stabilization_destination = copy_expression_tree(node);
    stabilize_object = make_assignment(51, stabilization_destination, object_expression);
    object_expression = node;
  }
  if ( (destructor_flags & 2) != 0 )
  {
    cursor = cxx_find_virtual_base_list(descriptor);
    if ( cursor )
    {
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class_14 != 98 )
          break;
        if ( !lib_strcmp(cursor->name_prefix_30, str_vbas) )
        {
          virtual_base_cleanup = (SdsNominalRecordCandidate *)cxx_build_subobject_destructor(&object_expression->type_header, cursor, nullptr, 0, &accumulated_cleanup_flags, 1);
          append_symbol_to_block_list(virtual_base_cleanup, &head);
        }
      }
    }
  }
  cursor = descriptor;
  if ( !call_existing_destructor )
    call_existing_destructor = cxx_find_class_destructor(descriptor) != nullptr;
  while ( 1 )
  {
    cursor = next_base_class_record(cursor);
    if ( !cursor )
      break;
    if ( (cursor->flags_08 & 0x2000000) == 0 )
    {
      base_cleanup = (SdsNominalRecordCandidate *)cxx_build_subobject_destructor(&object_expression->type_header, 0, cursor, 0, &accumulated_cleanup_flags, call_existing_destructor);
      append_symbol_to_block_list(base_cleanup, &head);
    }
  }
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class_14 != 98 || !lib_strcmp(cursor->name_prefix_30, str_vbst) )
      break;
    if ( (member->flags_08 & 0x2002000) == 0
      && !header_is_function(&member->type_header_18)
      && lib_strcmp(cursor->name_prefix_30, str_ivbp)
      && cxx_type_needs_destruction(&cursor->type_header_18) )
    {
      member_cleanup = (SdsNominalRecordCandidate *)cxx_build_subobject_destructor(&object_expression->type_header, cursor, nullptr, 2, &accumulated_cleanup_flags, 1);
      append_symbol_to_block_list(member_cleanup, &head);
    }
  }
  node = nullptr;
  for ( i = head; i; i = cleanup_block->next )
  {
    cleanup_block = i;
    for ( j = i->count - 1; j >= 0; --j )
      append_expression_sequence((SdsNodeCandidate **)&node, (SdsNodeCandidate *)cleanup_block->records[j]);
  }
  if ( (destructor_flags & 1) != 0 )
  {
    stable_object = cxx_copy_stable_object_expression(object_expression);
    deallocation = cxx_call_operator_delete(stable_object, (SdsFunctionDescriptorCandidate *)descriptor);
    append_expression_sequence((SdsNodeCandidate **)&node, (SdsNodeCandidate *)deallocation);
  }
  if ( node && stabilize_object )
    node = ccm1q_construct_49_50(49, stabilize_object, node);
  if ( cleanup_flags )
  {
    *cleanup_flags |= accumulated_cleanup_flags;
  }
  else if ( accumulated_cleanup_flags )
  {
    zero_constant = make_int_constant(0);
    null_cleanup_value = backend_convert_expression_type(zero_constant, &ccm1q_ref_004b4b40);
    cleanup_value = backend_convert_expression_type(node, &ccm1q_ref_004b4b40);
    return make_conditional(object_expression, cleanup_value, null_cleanup_value);
  }
  return node;
}
