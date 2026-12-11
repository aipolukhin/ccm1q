/* 0047f76e cxx_build_virtual_cast_thunk_body (READ: IDA. Builds a synthesized body for construction, destruction, copy construction or assignment.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern _DWORD __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *record) __asm__("FUN_0042fd14");
extern SdsNodeCandidate *__cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, int a3) __asm__("FUN_00427d8e");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, char a3, BOOL a4, _DWORD *a5) __asm__("FUN_0043c438");
extern _DWORD __cdecl cxx_reference_to_pointer_type(SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0042fe27");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int a1, unsigned int a2) __asm__("FUN_00414a34");
extern SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00414c62");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, SdsNodeCandidate *type_header, int a4, int a5) __asm__("FUN_004281c1");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_dovcthk[] __asm__("s_dovcthk_004ae940");
SdsNodeCandidate *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeaderCandidate *type_header, int thunk_kind, int original_method) __asm__("FUN_0047f76e");

SdsNodeCandidate *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeaderCandidate *type_header, int thunk_kind, int original_method)
{
  SdsNodeCandidate *object_parameter;
  int method_call;
  int checked_call;
  SdsNodeCandidate *source_parameter;
  SdsNodeCandidate *virtual_base_flag;
  SdsNodeCandidate *source_argument;
  SdsNominalRecordCandidate *cursor;
  SdsNodeCandidate *generated_body;
  SdsNodeCandidate *object_expression;
  SdsTypeHeaderCandidate destination;
  SdsNodeCandidate *source_reference;
  SdsTypeDescriptorCandidate *class_descriptor;

  cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
  next_parameter_record(&cursor, &cursor);
  object_parameter = make_variable_node((int)cursor);
  object_expression = make_indirection(object_parameter);
  ccm_header_base_step(&cursor->type_header_18, &destination);
  class_descriptor = struct_descriptor(&destination);
  if ( cxx_symbol_scope_id(class_descriptor) )
  {
    scope_stack_top -= 4;
    *(_WORD *)scope_stack_top = cxx_symbol_scope_id(class_descriptor);
    *(_WORD *)(scope_stack_top + 2) = 0;
  }
  switch ( thunk_kind )
  {
    case 1:
      if ( original_method )
      {
        generated_body = nullptr;
        if ( cxx_has_virtual_base((SdsNominalRecordCandidate *)class_descriptor) )
          generated_body = make_int_constant(0);
        goto LABEL_10;
      }
      if ( cxx_symbol_scope_id(class_descriptor) )
        scope_stack_top += 4;
      return cxx_synthesize_default_constructor((SdsNominalRecordCandidate *)class_descriptor, object_expression, 0);
    case 2:
      generated_body = cxx_synthesize_destructor((SdsNominalRecordCandidate *)class_descriptor, object_expression, 2, 0, nullptr);
      goto LABEL_20;
    case 3:
    case 4:
      next_parameter_record(&cursor, &cursor);
      source_parameter = make_variable_node((int)cursor);
      generated_body = make_indirection(source_parameter);
      source_reference = generated_body;
      cxx_reference_to_pointer_type(generated_body, generated_body);
      generated_body = make_indirection(generated_body);
      if ( original_method )
      {
        if ( thunk_kind == 3 && cxx_has_virtual_base((SdsNominalRecordCandidate *)class_descriptor) )
        {
          source_argument = generated_body;
          virtual_base_flag = make_int_constant(0);
          generated_body = cxx_prepend_call_argument((unsigned int)virtual_base_flag, (unsigned int)source_argument);
        }
LABEL_10:
        method_call = cxx_call_with_implicit_object(original_method, (int)object_expression, generated_body);
        checked_call = check_const_assignments(method_call);
        generated_body = effects_of(checked_call);
      }
      else
      {
        generated_body = cxx_synthesize_copy_operation((SdsNominalRecordCandidate *)class_descriptor, object_expression, generated_body, 0, thunk_kind == 4);
      }
      goto LABEL_20;
    default:
      ccm_template_error(str_dovcthk);
LABEL_20:
      if ( cxx_symbol_scope_id(class_descriptor) )
        scope_stack_top += 4;
      return generated_body;
  }
}
