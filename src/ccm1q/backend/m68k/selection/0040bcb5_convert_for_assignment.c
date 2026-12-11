/* 0040bcb5 convert_for_assignment (READ: a value converted to a target type as an assignment would (arithmetic conversion, pointer compatibility, the messages)) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl cxx_initialize_reference(SdsTypeHeaderCandidate *, SdsNodeCandidate *, int) __asm__("FUN_0042cd2e");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern SdsNodeCandidate *__cdecl cxx_convert_pointer(SdsTypeHeaderCandidate *, SdsNodeCandidate *, int) __asm__("FUN_0042d6c6");
extern char opt_50_dialect __asm__("DAT_004be690");
extern _DWORD __cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_different_pointer_types[] __asm__("s_%sdifferent_pointer_types_004a1b20");
extern _DWORD __cdecl types_assignable(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, _DWORD) __asm__("FUN_004871ea");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern int __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_no_conversion_to_defined[] __asm__("s_%sno_conversion_to_'%s'_defined_004a1b60");
extern _DWORD __cdecl describe_type_text(SdsTypeHeaderCandidate *) __asm__("FUN_00474ab0");
extern char str_invalid[] __asm__("s_%sinvalid_%s_004a1b80");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_004156a5");
extern _DWORD __cdecl convert_struct_value(SdsTypeHeaderCandidate *type_header, SdsNodeCandidate **, int) __asm__("FUN_0042c536");
extern SdsNodeCandidate *__cdecl cxx_convert_member_pointer(SdsTypeHeaderCandidate *target_type, SdsNodeCandidate *expression, int argument_index) __asm__("FUN_0045b7dd");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_incompatible_type_004a1b90[] __asm__("s_%sincompatible_type_004a1b90");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern _DWORD __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **) __asm__("FUN_00414e8b");
extern char str_incompatible_type_004a1b3c[] __asm__("s_%sincompatible_type_004a1b3c");
extern _DWORD __cdecl describe_type_for_message(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0040c392");
extern int __cdecl report_warning_with_two_texts(char *Format, int, int) __asm__("FUN_0048e330");
extern char str_casting_to[] __asm__("s_%scasting_to_%s_004a1b50");
extern int __cdecl report_format2_0x1b(char *Format, int, int) __asm__("FUN_0048f7c0");
extern char implicit_cast_warning __asm__("DAT_004a1a88");
extern _DWORD warning_enabled(_DWORD, const char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern char str_no_conversion_to_enumeration_t[] __asm__("s_%sno_conversion_to_enumeration_t_004a1afc");
extern int __cdecl argument_promotion_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487e73");
extern int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486ebb");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char truncation_warning __asm__("DAT_004a1a58");
extern BOOL __cdecl constant_fits_width(int, int) __asm__("FUN_0048f644");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int argument_index) __asm__("FUN_0040bcb5");

SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int argument_index)
{
  int enum_context_text; // eax
  unsigned __int8 target_promotion; // si
  int promotion_context_text; // eax
  int narrowing_context_text; // eax
  int pointer_context_text; // eax
  int integer_context_text; // eax
  int cast_context_text; // eax
  int zero_context_text; // eax
  SdsTypeDescriptorCandidate *class_descriptor; // eax
  int class_context_text; // eax
  int struct_context_text; // eax
  int incompatible_context_text; // eax
  int promotion_type_text; // [esp-4h] [ebp-6Ch]
  int cast_type_text; // [esp-4h] [ebp-6Ch]
  int zero_type_text; // [esp-4h] [ebp-6Ch]
  int class_name_text; // [esp-4h] [ebp-6Ch]
  int struct_type_text; // [esp-4h] [ebp-6Ch]
  _DWORD integer_ranks[16]; // [esp+10h] [ebp-58h]
  int target_integer_kind; // [esp+50h] [ebp-18h]
  SdsTypeHeaderCandidate *target_type; // [esp+54h] [ebp-14h]
  SdsTypeHeaderCandidate *type_header; // [esp+58h] [ebp-10h]
  _BYTE promoted_type[8]; // [esp+5Ch] [ebp-Ch] BYREF
  SdsNodeCandidate *value_node; // [esp+64h] [ebp-4h]

  if ( derivation_has_kind8(first_type) )
    return (SdsNodeCandidate *)cxx_initialize_reference(first_type, node, argument_index);
  node = (SdsNodeCandidate *)decay_operand(node);
  value_node = node;
  type_header = &node->type_header;
  if ( !arithmetic_conversion_code(first_type, &node->type_header) )
  {
    if ( header_is_pointer(first_type) && (header_is_pointer(type_header) || opt_50_dialect && derivation_has_kind16(type_header)) )
    {
      if ( opt_50_dialect )
        return cxx_convert_pointer(first_type, node, argument_index);
      if ( !types_assignable(first_type, type_header, 4)
        && (type_header->derivation_count != 1
         || (type_header->kind_qualifiers & 0xF) != 1
         || value_node->opcode != 8
         || (value_node->flags_candidate & 8) != 0
         || value_node->value_or_left_1c) )
      {
        pointer_context_text = diagnostic_context_text(argument_index);
        report_format_0x12(str_different_pointer_types, pointer_context_text);
      }
    }
    else
    {
      if ( ccm_header_is_integer(first_type) && header_is_pointer(type_header) )
        goto LABEL_42;
      if ( !header_is_pointer(first_type) || !ccm_header_is_integer(type_header) )
      {
        if ( type_base_code(first_type) == 10 )
        {
          if ( types_assignable(first_type, type_header, 0) )
          {
            return node;
          }
          else if ( opt_50_dialect
                 && type_base_code(type_header) == 10
                 && pointer_targets_compatible(type_header, first_type)
                 || convert_struct_value(first_type, &node, argument_index) )
          {
            return node;
          }
          else
          {
            if ( opt_50_dialect )
            {
              class_descriptor = struct_descriptor(first_type);
              class_name_text = (int)cxx_class_name_text((SdsNominalRecordCandidate *)class_descriptor);
              class_context_text = diagnostic_context_text(argument_index);
              report_error_with_two_texts(str_no_conversion_to_defined, class_context_text, class_name_text);
            }
            else
            {
              struct_type_text = describe_type_text(first_type);
              struct_context_text = diagnostic_context_text(argument_index);
              report_error_with_two_texts(str_invalid, struct_context_text, struct_type_text);
            }
            return nullptr;
          }
        }
        else if ( opt_50_dialect
               && type_base_code(type_header) == 10
               && cxx_convert_class_value(type_header, first_type, &node) )
        {
          return node;
        }
        else if ( opt_50_dialect && derivation_has_kind16(first_type) )
        {
          return (SdsNodeCandidate *)cxx_convert_member_pointer(first_type, node, argument_index);
        }
        else
        {
          incompatible_context_text = diagnostic_context_text(argument_index);
          report_error_with_text(str_incompatible_type_004a1b90, incompatible_context_text);
          return nullptr;
        }
      }
      if ( value_node->opcode != 8 || (value_node->flags_candidate & 8) != 0 || value_node->value_or_left_1c )
      {
LABEL_42:
        if ( opt_50_dialect )
        {
          integer_context_text = diagnostic_context_text(argument_index);
          report_error_with_text(str_incompatible_type_004a1b3c, integer_context_text);
        }
        else
        {
          cast_type_text = describe_type_for_message(first_type);
          cast_context_text = diagnostic_context_text(argument_index);
          report_warning_with_two_texts(str_casting_to, cast_context_text, cast_type_text);
        }
      }
      else if ( !opt_50_dialect && warning_enabled(opt_19, &implicit_cast_warning) && argument_index )
      {
        zero_type_text = describe_type_for_message(first_type);
        zero_context_text = diagnostic_context_text(argument_index);
        report_format2_0x1b(&implicit_cast_warning, zero_context_text, zero_type_text);
      }
    }
    return backend_convert_expression_type(node, first_type);
  }
  if ( opt_50_dialect && (first_type->kind_qualifiers & 0xF) == 9 && !types_assignable(first_type, type_header, 0) )
  {
    enum_context_text = diagnostic_context_text(argument_index);
    report_error_with_text(str_no_conversion_to_enumeration_t, enum_context_text);
  }
  if ( !argument_index || opt_50_dialect )
  {
    target_type = first_type;
  }
  else
  {
    promoted_type[0] = argument_promotion_code(first_type);
    promoted_type[1] = 0;
    target_type = (SdsTypeHeaderCandidate *)promoted_type;
  }
  if ( !opt_50_dialect )
  {
    if ( warning_enabled(opt_19, &implicit_cast_warning) )
    {
      if ( argument_index )
      {
        target_promotion = argument_promotion_code(first_type);
        if ( ((argument_promotion_code(type_header) & 0xF ^ target_promotion) & 0xF) != 0 )
        {
          promotion_type_text = describe_type_for_message(first_type);
          promotion_context_text = diagnostic_context_text(argument_index);
          report_format2_0x1b(&implicit_cast_warning, promotion_context_text, promotion_type_text);
        }
      }
    }
  }
  if ( warning_enabled(opt_19, &truncation_warning) )
  {
    target_integer_kind = integer_kind_code(first_type) & 0xF;
    if ( target_integer_kind )
    {
      if ( (integer_kind_code(type_header) & 0xF) == 5 )
      {
        integer_ranks[2] = 1;
        integer_ranks[3] = 2;
        integer_ranks[4] = 3;
        integer_ranks[5] = 4;
        if ( (int)integer_ranks[target_integer_kind] < 4
          && (value_node->opcode != 8
           || (value_node->flags_candidate & 8) != 0
           || !constant_fits_width(value_node->value_or_left_1c, 8 * ccm_type_widths[target_integer_kind & 0xF])) )
        {
          narrowing_context_text = diagnostic_context_text(argument_index);
          report_warning_with_text(&truncation_warning, narrowing_context_text);
        }
      }
    }
  }
  return backend_convert_expression_type(node, target_type);
}
