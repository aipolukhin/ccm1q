/* 0040ff38 bcall (BINARY_PREFIX: strings bcall - ...) */
#include "ccm1q_raw.h"
extern int diagnostic_function_symbol __asm__("DAT_004be874");
extern _UNKNOWN str_empty_name_004a1e18 __asm__("DAT_004a1e18");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bcall_no_barg[] __asm__("s_bcall_-_no_barg_004a1e1c");
extern int __cdecl report_format2_0x1b(char *Format, int, int) __asm__("FUN_0048f7c0");
extern char str_without_prototype __asm__("DAT_004a1c00");
extern char str_call[] __asm__("DAT_004a1e2c");
extern _DWORD warning_enabled(_DWORD, const char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern SdsNodeCandidate *__cdecl convert_call_argument(SdsNodeCandidate *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal) __asm__("FUN_0040c4c5");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern _DWORD __cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_too_few_arguments[] __asm__("s_%stoo_few_arguments_004a1c90");
extern _UNKNOWN str_empty_name_004a1e34 __asm__("DAT_004a1e34");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_expand_inline_call(SdsNodeCandidate **, SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0044c7ee");
extern int function_call_count __asm__("DAT_004bd674");
extern SdsNodeCandidate *__cdecl make_typed_node(int opcode, SdsNodeCandidate *left, SdsNodeCandidate *right, unsigned int auxiliary24, SdsTypeHeaderCandidate *result_type) __asm__("FUN_0040b773");
SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");

SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node)
{
  int diagnostic_prefix; // eax
  int saved_diagnostic_symbol; // [esp+Ch] [ebp-30h]
  int pushed_argument_bytes; // [esp+10h] [ebp-2Ch] BYREF
  char *callee_name; // [esp+14h] [ebp-28h]
  bool has_prototype; // [esp+18h] [ebp-24h]
  SdsNodeCandidate *dialect_call_node; // [esp+1Ch] [ebp-20h] BYREF
  SdsTypeHeaderCandidate call_result_type; // [esp+20h] [ebp-1Ch] BYREF
  int argument_ordinal; // [esp+28h] [ebp-14h] BYREF
  SdsFunctionDescriptorCandidate *function_descriptor; // [esp+2Ch] [ebp-10h]
  SdsNominalRecordCandidate *parameter_cursor; // [esp+30h] [ebp-Ch] BYREF
  SdsTypeHeaderCandidate callee_type; // [esp+34h] [ebp-8h] BYREF

  if ( diagnostic_function_symbol )
    callee_name = (char *)(diagnostic_function_symbol + 48);
  else
    callee_name = (char *)&str_empty_name_004a1e18;
  copy_words8(&callee_type, callee_node);
  function_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&callee_type);
  if ( !function_descriptor )
    ccm_template_error(str_bcall_no_barg);
  has_prototype = (function_descriptor->flags_and_argument_count_04 & 1) != 0;
  if ( has_prototype )
  {
    parameter_cursor = (SdsNominalRecordCandidate *)function_descriptor;
  }
  else
  {
    if ( !diagnostic_function_symbol || (*(_BYTE *)(diagnostic_function_symbol + 10) & 1) == 0 )
    {
      if ( warning_enabled(opt_19, &str_without_prototype) )
      {
        report_format2_0x1b(&str_without_prototype, (int)callee_name, (int)str_call);
        if ( diagnostic_function_symbol )
          *(_DWORD *)(diagnostic_function_symbol + 8) |= 0x10000u;
      }
    }
    parameter_cursor = nullptr;
  }
  pushed_argument_bytes = 0;
  if ( argument_tree )
  {
    saved_diagnostic_symbol = diagnostic_function_symbol;
    argument_ordinal = 1;
    argument_tree = convert_call_argument(argument_tree, &pushed_argument_bytes, (void **)&parameter_cursor, &argument_ordinal);
    diagnostic_function_symbol = saved_diagnostic_symbol;
  }
  if ( has_prototype )
  {
    if ( parameter_cursor )
    {
      next_parameter_record(&parameter_cursor, &parameter_cursor);
      if ( parameter_cursor->record_class_14 != 115 )
      {
        diagnostic_prefix = diagnostic_context_text(-1);
        report_format_0x12(str_too_few_arguments, diagnostic_prefix);
      }
    }
  }
  if ( diagnostic_function_symbol )
    callee_name = (char *)(diagnostic_function_symbol + 48);
  else
    callee_name = (char *)&str_empty_name_004a1e34;
  ccm_set_descriptor_count(function_descriptor, pushed_argument_bytes, callee_name, 1);
  ccm_header_base_step(&callee_type, &call_result_type);
  if ( opt_50_dialect
    && *callee_name
    && (*(_BYTE *)(diagnostic_function_symbol + 9) & 0x40) != 0
    && cxx_expand_inline_call(&dialect_call_node, argument_tree, &call_result_type) )
  {
    return dialect_call_node;
  }
  ++function_call_count;
  if ( argument_tree )
    return make_typed_node(48, argument_tree, callee_node, pushed_argument_bytes, &call_result_type);
  else
    return make_typed_node(31, callee_node, nullptr, pushed_argument_bytes, &call_result_type);
}
