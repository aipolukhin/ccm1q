/* 0044c7ee cxx_expand_inline_call (READ: IDA. Expands a saved inline expression using up to eight actual arguments. For calls that stay out of line, queues the callee and emits the original warning when requested.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_inline_fragments __asm__("DAT_004bd618");
extern int cxx_saved_inline_count __asm__("DAT_004bd61c");
extern SdsNameListBlock *cxx_inline_scope_markers __asm__("DAT_004bd614");
extern SdsNominalRecordCandidate *current_function_symbol __asm__("DAT_004bd6a8");
extern int __cdecl cxx_count_function_parameters(int *, const SdsTypeHeaderCandidate *, unsigned int) __asm__("FUN_00430302");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_cxxinlf[] __asm__("s_cxxinlf_004a759c");
extern char str_cxxinlf_004a75a4[] __asm__("s_cxxinlf_004a75a4");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_004870a2");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00489c3c");
extern int __cdecl header_is_arithmetic(SdsTypeHeaderCandidate *) __asm__("FUN_00485b6f");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern void __cdecl cxx_mark_inline_arguments(const SdsNodeCandidate *, SdsNominalRecordCandidate *const *, int *, int) __asm__("FUN_00406eec");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_00455624");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, _BYTE *, SdsNodeCandidate *) __asm__("FUN_0040f033");
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
extern int __cdecl cxx_copy_saved_argument_parameters(SdsNominalRecordCandidate *) __asm__("FUN_004077cd");
extern SdsNodeCandidate *__cdecl cxx_copy_saved_argument_tree(_DWORD *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate **) __asm__("FUN_004075e0");
extern SdsNodeCandidate *__cdecl cxx_substitute_inline_arguments(SdsNodeCandidate *, SdsNominalRecordCandidate *const *, SdsNodeCandidate *const *, int, int *) __asm__("FUN_0040716d");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *) __asm__("FUN_0042f58d");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8, unsigned int, _DWORD *) __asm__("FUN_0040b670");
extern int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *) __asm__("FUN_004149d0");
extern int cxx_suppress_lifetime_inlining __asm__("DAT_004bd4c0");
extern __int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *) __asm__("FUN_0044cd96");
extern char __cdecl report_warning_with_text(char *, int) __asm__("FUN_0048f820");
extern char str_inline_used_before_definition[] __asm__("DAT_004a75ac");
extern char opt_75 __asm__("DAT_004be6b5");
int __cdecl cxx_expand_inline_call(SdsNodeCandidate **result, SdsNodeCandidate *argument_tree, SdsTypeHeaderCandidate *result_type) __asm__("FUN_0044c7ee");

int __cdecl cxx_expand_inline_call(SdsNodeCandidate **result, SdsNodeCandidate *argument_tree, SdsTypeHeaderCandidate *result_type)
{
  SdsNominalRecordCandidate *callee = diagnostic_function_symbol;
  if ( (callee->flags_08 & 0x4000) != 0 && callee->record_class_14 == 8 )
  {
    SdsNodeCandidate *saved_expression = nullptr;
    SdsNominalRecordCandidate *saved_formals;
    if ( diagnostic_function_symbol != current_function_symbol )
    {
      saved_expression = (SdsNodeCandidate *)get_compiler_list_entry(cxx_inline_fragments, *(_DWORD *)&callee->flags_04, cxx_saved_inline_count, 0);
      saved_formals = (SdsNominalRecordCandidate *)get_compiler_list_entry(cxx_inline_scope_markers, *(_DWORD *)&callee->flags_04, cxx_saved_inline_count, 0);
    }
    if ( saved_expression && ((callee->flags_08 & 0x8000) == 0 || !cxx_suppress_lifetime_inlining) )
    {
      int marked_formals;
      const int argument_count = cxx_count_function_parameters(&marked_formals, &callee->type_header_18, 0);
      if ( argument_count <= 8 && cxx_argument_tree_count(argument_tree) >= argument_count )
      {
        /* Native stack arrays at EBP-78h, EBP-44h, and EBP-20h. */
        SdsNodeCandidate *arguments[8];
        SdsNominalRecordCandidate *formals[8];
        int needs_temporary[8];
        SdsNodeCandidate *expression = nullptr;
        if ( argument_count )
        {
          int remaining = argument_count;
          SdsNodeCandidate *argument = argument_tree;
          while ( remaining > 1 && argument && argument->opcode == 50 )
          {
            SdsNodeCandidate *list = argument;
            argument = (SdsNodeCandidate *)list->value_or_left_1c;
            if ( argument->opcode != 33 )
              ccm_template_error(str_cxxinlf);
            arguments[--remaining] = (SdsNodeCandidate *)argument->value_or_left_1c;
            argument = (SdsNodeCandidate *)list->value_hi_or_right_20;
          }
          if ( !argument || argument->opcode != 33 )
            ccm_template_error(str_cxxinlf_004a75a4);
          arguments[--remaining] = (SdsNodeCandidate *)argument->value_or_left_1c;

          SdsNominalRecordCandidate *cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&diagnostic_function_symbol->type_header_18);
          for ( int index = 0; ; ++index )
          {
            SdsNominalRecordCandidate *formal = *next_parameter_record(&cursor, &cursor);
            if ( formal->record_class_14 == 's' )
              break;
            formals[index] = cursor;
            if ( header_is_arithmetic(&cursor->type_header_18) )
              arguments[index] = backend_convert_expression_type(arguments[index], &cursor->type_header_18);
          }
          int index;
          for ( index = 0; index < argument_count; ++index )
            needs_temporary[index] = has_side_effects((int)arguments[index]);
          for ( index = 0; index < argument_count && needs_temporary[index]; ++index )
            ;
          if ( index != argument_count )
            cxx_mark_inline_arguments(saved_expression, formals, needs_temporary, argument_count);
          for ( index = 0; index < argument_count; ++index )
          {
            if ( needs_temporary[index] )
            {
              SdsNodeCandidate *temporary = (SdsNodeCandidate *)make_temporary(&arguments[index]->type_header);
              SdsNodeCandidate *original_argument = arguments[index];
              _BYTE *temporary_copy = (_BYTE *)copy_expression_tree((_DWORD *)temporary);
              SdsNodeCandidate *assignment = make_assignment(51, temporary_copy, original_argument);
              arguments[index] = temporary;
              if ( expression )
                expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)expression, (_BYTE *)assignment);
              else
                expression = assignment;
            }
          }
        }
        SdsNominalRecordCandidate **active_formals = (SdsNominalRecordCandidate **)cxx_copy_saved_argument_parameters(saved_formals);
        SdsNodeCandidate *inline_body = cxx_copy_saved_argument_tree((_DWORD *)saved_expression, saved_formals, active_formals);
        if ( expression )
          expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)expression, (_BYTE *)inline_body);
        else
          expression = inline_body;
        if ( argument_count )
        {
          int replaced;
          expression = cxx_substitute_inline_arguments(expression, formals, arguments, argument_count, &replaced);
        }
        if ( header_is_void((_BYTE *)result_type) || (diagnostic_function_symbol->flags_08 & 0x8000) != 0 )
        {
          SdsNodeCandidate *zero = make_int_constant(0);
          SdsNodeCandidate *void_value = backend_convert_expression_type(zero, &ccm1q_ref_004b4b40);
          expression = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)expression, (_BYTE *)void_value);
        }
        else if ( derivation_has_kind8(result_type) )
          copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)result_type);
        else
          expression = backend_convert_expression_type(expression, result_type);

        SdsTypeHeaderCandidate expression_type;
        copy_words8((unsigned int *)&expression_type, (const unsigned int *)&expression->type_header);
        *result = make_unary_node(32, (unsigned int)expression, (_DWORD *)&expression_type);
        return 1;
      }
    }
    queue_cxx_static_initializer(diagnostic_function_symbol);
    if ( !saved_expression )
      diagnostic_function_symbol->flags_08 &= ~0x4000u;
  }
  if ( (callee->flags_08 & 0x4000) != 0 && callee->record_class_14 != 'b' )
  {
    if ( opt_75 && (diagnostic_function_symbol->flags_08 & 0x400) == 0 )
      report_warning_with_text(str_inline_used_before_definition, (int)diagnostic_function_symbol->name_prefix_30);
    queue_cxx_static_initializer(diagnostic_function_symbol);
  }
  return 0;
}
