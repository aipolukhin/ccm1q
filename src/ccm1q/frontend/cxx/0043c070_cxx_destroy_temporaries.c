/* 0043c070 cxx_destroy_temporaries (READ: IDA. Builds destruction for recorded expression temporaries and preserves the expression value when requested.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_expression_destructor_records __asm__("DAT_004bd6d8");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *) __asm__("FUN_0043ce36");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *, int) __asm__("FUN_00401411");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern int __cdecl cxx_copy_stable_object_expression(int) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, _DWORD *) __asm__("FUN_00414c88");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern int __cdecl effects_of(int) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *, SdsNodeCandidate *, char, BOOL, _DWORD *) __asm__("FUN_0043c438");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00489c3c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_004101bc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_temporary_companion(const SdsNominalRecordCandidate *) __asm__("FUN_0043cee3");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, _BYTE *, SdsNodeCandidate *) __asm__("FUN_0040f033");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_00455624");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **expression_slot, int preserve_value) __asm__("FUN_0043c070");

SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **expression_slot, int preserve_value)
{
  SdsNodeCandidate *guard_initializers = nullptr;
  SdsNodeCandidate *destructions = nullptr;
  for ( SdsNameListBlock *block = cxx_expression_destructor_records; block; block = block->next )
  {
    for ( int index = block->count - 1; index >= 0; --index )
    {
      SdsNominalRecordCandidate *temporary_symbol = block->records[index];
      if ( !temporary_symbol )
        continue;
      _DWORD call_flags = 0;
      temporary_symbol->flags_08 |= 0x8000000;
      SdsNominalRecordCandidate *declaring_class = (SdsNominalRecordCandidate *)struct_descriptor(&temporary_symbol->type_header_18);
      SdsNodeCandidate *object_address = make_variable_node((int)temporary_symbol);
      SdsNominalRecordCandidate *destructor = cxx_find_class_destructor(declaring_class);
      SdsNodeCandidate *destruction;
      if ( destructor )
      {
        cxx_check_member_access(destructor, 0, declaring_class, nullptr, 0, nullptr, 0);
        SdsNodeCandidate *argument = make_int_constant(2);
        SdsNodeCandidate *address_copy = (SdsNodeCandidate *)cxx_copy_stable_object_expression((int)object_address);
        SdsNodeCandidate *call = cxx_build_implicit_object_call(destructor, address_copy, argument, &call_flags);
        int checked_call = check_const_assignments((int)call);
        destruction = (SdsNodeCandidate *)effects_of(checked_call);
      }
      else
      {
        SdsNodeCandidate *address_copy = (SdsNodeCandidate *)cxx_copy_stable_object_expression((int)object_address);
        destruction = cxx_synthesize_destructor(declaring_class, address_copy, 2, 0, &call_flags);
      }
      if ( call_flags && destruction )
      {
        SdsNodeCandidate *zero = make_int_constant(0);
        SdsNodeCandidate *empty = backend_convert_expression_type(zero, &ccm1q_ref_004b4b40);
        SdsNodeCandidate *body = backend_convert_expression_type(destruction, &ccm1q_ref_004b4b40);
        destruction = make_conditional((_BYTE *)object_address, body, empty);
      }
      if ( !destruction )
        continue;
      SdsNominalRecordCandidate *guard = cxx_find_temporary_companion(temporary_symbol);
      if ( guard )
      {
        SdsNodeCandidate *zero = make_int_constant(0);
        _BYTE *guard_address = (_BYTE *)make_variable_node((int)guard);
        _BYTE *guard_value = (_BYTE *)make_indirection(guard_address);
        SdsNodeCandidate *clear_guard = make_assignment(51, guard_value, zero);
        append_expression_sequence(&guard_initializers, clear_guard);
        zero = make_int_constant(0);
        SdsNodeCandidate *empty = backend_convert_expression_type(zero, &ccm1q_ref_004b4b40);
        SdsNodeCandidate *body = backend_convert_expression_type(destruction, &ccm1q_ref_004b4b40);
        guard_address = (_BYTE *)make_variable_node((int)guard);
        guard_value = (_BYTE *)make_indirection(guard_address);
        destruction = make_conditional(guard_value, body, empty);
      }
      append_expression_sequence(&destructions, destruction);
    }
  }
  cxx_temporaries_pending = 0;
  SdsNodeCandidate *expression = *expression_slot;
  if ( guard_initializers )
  {
    if ( expression )
      expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)guard_initializers, (_BYTE *)expression);
    else
      expression = guard_initializers;
  }
  SdsNodeCandidate *saved_value = nullptr;
  if ( destructions )
  {
    if ( !preserve_value || !*expression_slot || (*expression_slot)->opcode == 8 || (*expression_slot)->opcode == 12 )
    {
      if ( expression )
        expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)expression, (_BYTE *)destructions);
      else
        expression = destructions;
    }
    else
    {
      saved_value = (SdsNodeCandidate *)make_temporary(&(*expression_slot)->type_header);
      _BYTE *destination = (_BYTE *)copy_expression_tree((_DWORD *)saved_value);
      SdsNodeCandidate *assignment = make_assignment(51, destination, expression);
      expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)assignment, (_BYTE *)destructions);
    }
  }
  if ( saved_value )
    expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)expression, (_BYTE *)saved_value);
  *expression_slot = expression;
  return expression;
}
