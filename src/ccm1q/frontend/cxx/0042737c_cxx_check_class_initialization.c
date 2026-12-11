/* 0042737c cxx_check_class_initialization (READ: IDA. Diagnoses uninitialized virtual and direct bases, class-valued members, const members and reference members. A declared constructor satisfies the class-completion check.) */
#include "ccm1q_raw.h"
extern char str_requires_constructor[] __asm__("s_requires_constructor_004a4f48");
extern char str_must_be_initialized[] __asm__("s_must_be_initialized_004a4f60");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_virtual_base[] __asm__("s_virtual_base_'%s'%s_004a4f78");
extern int __cdecl cxx_default_constructor_missing(SdsTypeHeaderCandidate *type_header, int *) __asm__("FUN_00428f60");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern char str_base_class[] __asm__("s_base_class_'%s'%s_004a4f8c");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern char str_member_class_object[] __asm__("s_member_class_object_'%s'%s_004a4fa0");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_constructor_for_member_inac[] __asm__("s_constructor_for_member_'%s'_inac_004a4fbc");
extern char str_const_member[] __asm__("s_const_member_'%s'%s_004a4fe8");
extern char str_reference_member[] __asm__("s_reference_member_'%s'%s_004a4ffc");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f697");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
SdsNominalRecordCandidate *__cdecl cxx_check_class_initialization(SdsNominalRecordCandidate *class_record, int completing_class) __asm__("FUN_0042737c");

SdsNominalRecordCandidate *__cdecl cxx_check_class_initialization(SdsNominalRecordCandidate *class_record, int completing_class)
{
  SdsNominalRecordCandidate *result;
  char *requirement_text;
  int constructor_access;
  SdsNominalRecordCandidate *base_class;
  SdsNominalRecordCandidate *member;

  if ( !completing_class || (result = first_constructor_record(class_record), (member = result) == nullptr) )
  {
    if ( completing_class )
      requirement_text = str_requires_constructor;
    else
      requirement_text = str_must_be_initialized;
    if ( (class_record->flags_08 & 0x8000) == 0 )
    {
      member = cxx_find_virtual_base_list(class_record);
      if ( member )
      {
        while ( 1 )
        {
          next_member_record(&member, &member);
          if ( !member || member->record_class_14 != 'b' )
            break;
          if ( !lib_strcmp(member->name_prefix_30, str_vbas) && !member->constructor_initializer_slot_12 )
          {
            if ( cxx_default_constructor_missing(&member->type_header_18, &constructor_access) )
            {
              base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&member->type_header_18);
              report_error_with_two_texts(str_virtual_base, (int)base_class->name_prefix_30, (int)requirement_text);
            }
          }
        }
      }
    }
    member = class_record;
    while ( 1 )
    {
      member = next_base_class_record(member);
      if ( !member )
        break;
      if ( (member->flags_08 & 0x2000000) == 0
        && !member->constructor_initializer_slot_12
        && cxx_default_constructor_missing(&member->type_header_18, &constructor_access) )
      {
        base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&member->type_header_18);
        report_error_with_two_texts(str_base_class, (int)base_class->name_prefix_30, (int)requirement_text);
      }
    }
    member = class_record;
    /* EAX carries the iterator, record class, or comparison result on exit. */
    while ( 1 )
    {
      result = (SdsNominalRecordCandidate *)next_member_record(&member, &member);
      if ( !member )
        break;
      result = (SdsNominalRecordCandidate *)member->record_class_14;
      if ( result != (SdsNominalRecordCandidate *)'b' )
        break;
      result = (SdsNominalRecordCandidate *)lib_strcmp(member->name_prefix_30, str_vbst);
      if ( !result )
        break;
      if ( (member->flags_08 & 0x2002000) == 0
        && !member->constructor_initializer_slot_12
        && lib_strcmp(member->name_prefix_30, str_ivbp) )
      {
        if ( cxx_is_constructed_aggregate(&member->type_header_18) )
        {
          if ( cxx_default_constructor_missing(&member->type_header_18, &constructor_access) )
          {
            report_error_with_two_texts(str_member_class_object, (int)member->name_prefix_30, (int)requirement_text);
          }
          else if ( completing_class && constructor_access )
          {
            report_error_with_text(str_constructor_for_member_inac, (int)member->name_prefix_30);
          }
        }
        else if ( ccm_qualifier_test(&member->type_header_18, 0x40u, 1u) )
        {
          report_error_with_two_texts(str_const_member, (int)member->name_prefix_30, (int)requirement_text);
        }
        else if ( derivation_has_kind8(&member->type_header_18) )
        {
          report_error_with_two_texts(str_reference_member, (int)member->name_prefix_30, (int)requirement_text);
        }
      }
    }
  }
  return result;
}
