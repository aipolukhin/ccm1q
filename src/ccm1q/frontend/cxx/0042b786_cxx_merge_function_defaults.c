/* 0042b786 cxx_merge_function_defaults (READ: IDA. Checks overload redeclarations and merges default arguments from an earlier declaration, updating inline parameter references when needed.) */
/* IDA 0042b786. While searching earlier declarations, a nonzero +0x15 byte on a parameter rejects that
 * candidate. The same offset is declared linkage in symbol records. */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_operator_function_cannot_have_de[] __asm__("s_operator_function_cannot_have_de_004a5578");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *__cdecl cxx_find_matching_member_function(SdsNominalRecordCandidate *cursor, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00430aa8");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, int, int) __asm__("FUN_004304c4");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_function_already_declared_w[] __asm__("s_function_'%s'_already_declared_w_004a55a8");
extern char current_storage_class __asm__("DAT_004bdc14");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern void *rt_memmove(void *, const void *, size_t);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern void __cdecl cxx_update_inline_parameters(int, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0044cefa");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern const unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern char str_redefinition_of_default_argument[] __asm__("s_redefinition_of_default_argument_004a55e0");
extern char str_default_argument_not_at_end_of_l[] __asm__("s_default_argument_not_at_end_of_l_004a5604");
extern char str_hidden_this_merge[] __asm__("DAT_004a55d8");
extern char str_hidden_this_cleanup[] __asm__("DAT_004a5628");
void __cdecl cxx_merge_function_defaults(SdsNominalRecordCandidate *owning_class, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042b786");

void __cdecl cxx_merge_function_defaults(SdsNominalRecordCandidate *owning_class, SdsTypeHeaderCandidate *type_header)
{
  unsigned int new_function_descriptor;
  int previous_parameter_index;
  int parameter_count;
  int parameter_number;
  int parameter_index;
  int seen_default;
  int prior_default_count;
  int misplaced_default_boundary;
  SdsNominalRecordCandidate *previous_parameter;
  int new_default_count;
  SdsNominalRecordCandidate *parameter;
  char *saved_identifier;
  int skip_this;
  SdsNominalRecordCandidate *declaration;

  parameter_count = cxx_count_function_parameters(&new_default_count, type_header, 8u);
  if ( parameter_count < 0 )
    parameter_count = -(parameter_count + 1);
  if ( (cxx_scope_qualifier & new_default_count) != 0 )
    ccm_raw_template_message(str_operator_function_cannot_have_de);
  if ( owning_class )
  {
    saved_identifier = nullptr;
    if ( cxx_current_class != owning_class )
    {
      saved_identifier = backend_save_operand_text(identifier_text);
      int separator = (int)lib_strlen(identifier_text) - 1;
      while ( separator > 0 && (identifier_text[separator] != ':' || identifier_text[separator - 1] != ':') )
        --separator;

      if ( separator + 1 > 2 )
      {
        const char *member_name = identifier_text + separator + 1;
        if ( *member_name == '~' )
        {
          identifier_text[0] = '~';
          identifier_text[1] = 0;
        }
        else if ( !lib_strcmp(member_name, owning_class->name_prefix_30) )
          identifier_text[0] = 0;
        else
          rt_memmove(identifier_text, member_name, lib_strlen(member_name) + 1);
      }
    }
    declaration = cxx_find_matching_member_function(owning_class, type_header);
    if ( saved_identifier )
      ccm_restore_diagnostic_text(identifier_text, saved_identifier);
  }
  else
  {
    declaration = find_symbol_of_type(4u, type_header);
    if ( declaration && !current_storage_class )
    {
      previous_parameter = declaration;
      while ( previous_parameter->unknown_15[0] || !cxx_compare_function_types(&declaration->type_header_18, type_header, 2, 0) )
      {
        previous_parameter = cxx_next_same_name_in_scope(previous_parameter, 4u);
        if ( !previous_parameter )
          goto merge_defaults;
      }
      report_error_with_text(str_function_already_declared_w, (int)identifier_text);
    }
  }
merge_defaults:
  prior_default_count = 0;
  if ( declaration )
  {
    if ( header_is_function(&declaration->type_header_18) )
    {
      cxx_count_function_parameters(&prior_default_count, &declaration->type_header_18, 8u);
      if ( prior_default_count )
        previous_parameter = cxx_find_formal_parameter(parameter_count - prior_default_count, &declaration->type_header_18, 8u);
    }
  }
  if ( new_default_count || prior_default_count )
  {
    if ( declaration && (owning_class || cxx_symbol_scope_id(declaration) == scope_stack_top[0]) )
    {
      if ( (declaration->flags_08 & 0x4000) != 0 && declaration->record_class_14 == 8 )
      {
        SdsNominalRecordCandidate *new_parameters = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
        SdsNominalRecordCandidate *old_parameters = (SdsNominalRecordCandidate *)ccm_function_descriptor(&declaration->type_header_18);
        cxx_update_inline_parameters(*(_DWORD *)&declaration->flags_04, old_parameters, new_parameters);
      }
      new_function_descriptor = ccm_function_descriptor(type_header);
      set_derivation_at((int)&declaration->type_header_18, 0, 2, new_function_descriptor);
    }
    misplaced_default_boundary = 0;
    seen_default = 0;
    parameter_number = 0;
    declaration = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
    skip_this = 1;
    while ( 1 )
    {
      parameter = *next_parameter_record(&declaration, &declaration);
      if ( parameter->record_class_14 == 's' )
        break;
      if ( skip_this && !lib_strcmp(parameter->name_prefix_30, str_hidden_this_merge) )
      {
        skip_this = 0;
      }
      else
      {
        ++parameter_number;
        if ( (parameter->flags_08 & 0x4000) != 0 )
        {
          if ( parameter_count - prior_default_count < parameter_number )
          {
            ccm_raw_template_message(str_redefinition_of_default_argument);
            next_parameter_record(&previous_parameter, &previous_parameter);
          }
          seen_default = 1;
        }
        else if ( seen_default && parameter_count - prior_default_count >= parameter_number )
        {
          if ( !misplaced_default_boundary )
            ccm_raw_template_message(str_default_argument_not_at_end_of_l);
          misplaced_default_boundary = parameter_number;
        }
        else if ( parameter_count - prior_default_count < parameter_number )
        {
          parameter = declaration;
          declaration->flags_08 |= 0x4000u;
          parameter->default_argument_slot_12 = previous_parameter->default_argument_slot_12;
          next_parameter_record(&previous_parameter, &previous_parameter);
        }
      }
    }
    if ( misplaced_default_boundary )
    {
      parameter_index = 0;
      declaration = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
      skip_this = 1;
      while ( 1 )
      {
        parameter = *next_parameter_record(&declaration, &declaration);
        if ( parameter->record_class_14 == 's' )
          break;
        if ( skip_this && !lib_strcmp(parameter->name_prefix_30, str_hidden_this_cleanup) )
        {
          skip_this = 0;
        }
        else
        {
          previous_parameter_index = parameter_index++;
          if ( misplaced_default_boundary == previous_parameter_index )
            return;
          if ( (parameter->flags_08 & 0x4000) != 0 )
            declaration->flags_08 &= ~0x4000u;
        }
      }
    }
  }
}
