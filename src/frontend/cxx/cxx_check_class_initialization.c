/* Diagnoses uninitialized virtual and direct bases, class-valued members, const members and reference members. A declared constructor satisfies the class-completion check. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern char str_requires_constructor[];
extern char str_must_be_initialized[];
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *descriptor);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_virtual_base[];
extern int __cdecl cxx_default_constructor_missing(SdsTypeHeader *type_header, int *);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbas[];
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern char str_base_class[];
extern char str_vbst[];
extern char str_member_class_object[];
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_constructor_for_member_inac[];
extern char str_const_member[];
extern char str_reference_member[];
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type_header);
extern char str_ivbp[];
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
SdsSymbol *__cdecl cxx_check_class_initialization(SdsSymbol *class_record, int completing_class);

SdsSymbol *__cdecl cxx_check_class_initialization(SdsSymbol *class_record, int completing_class)
{
  SdsSymbol *result;
  char *requirement_text;
  int constructor_access;
  SdsSymbol *base_class;
  SdsSymbol *member;

  if ( !completing_class || (result = first_constructor_record(class_record), (member = result) == 0) )
  {
    if ( completing_class )
      requirement_text = str_requires_constructor;
    else
      requirement_text = str_must_be_initialized;
    if ( (class_record->flags & 0x8000) == 0 )
    {
      member = cxx_find_virtual_base_list(class_record);
      if ( member )
      {
        while ( 1 )
        {
          next_member_record(&member, &member);
          if ( !member || member->record_class != SDS_SYMBOL_MEMBER )
            break;
          if ( !lib_strcmp(member->name, str_vbas) && !member->constructor_initializer_slot )
          {
            if ( cxx_default_constructor_missing(&member->type_header, &constructor_access) )
            {
              base_class = (SdsSymbol *)ccm_function_descriptor(&member->type_header);
              report_error_with_two_texts(str_virtual_base, (int)base_class->name, (int)requirement_text);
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
      if ( (member->flags & 0x2000000) == 0
        && !member->constructor_initializer_slot
        && cxx_default_constructor_missing(&member->type_header, &constructor_access) )
      {
        base_class = (SdsSymbol *)ccm_function_descriptor(&member->type_header);
        report_error_with_two_texts(str_base_class, (int)base_class->name, (int)requirement_text);
      }
    }
    member = class_record;
    /* EAX carries the iterator, record class, or comparison result on exit. */
    while ( 1 )
    {
      result = (SdsSymbol *)next_member_record(&member, &member);
      if ( !member )
        break;
      result = (SdsSymbol *)member->record_class;
      if ( result != (SdsSymbol *)'b' )
        break;
      result = (SdsSymbol *)lib_strcmp(member->name, str_vbst);
      if ( !result )
        break;
      if ( (member->flags & 0x2002000) == 0
        && !member->constructor_initializer_slot
        && lib_strcmp(member->name, str_ivbp) )
      {
        if ( cxx_is_constructed_aggregate(&member->type_header) )
        {
          if ( cxx_default_constructor_missing(&member->type_header, &constructor_access) )
          {
            report_error_with_two_texts(str_member_class_object, (int)member->name, (int)requirement_text);
          }
          else if ( completing_class && constructor_access )
          {
            report_error_with_text(str_constructor_for_member_inac, (int)member->name);
          }
        }
        else if ( ccm_qualifier_test(&member->type_header, 0x40u, 1u) )
        {
          report_error_with_two_texts(str_const_member, (int)member->name, (int)requirement_text);
        }
        else if ( derivation_has_kind8(&member->type_header) )
        {
          report_error_with_two_texts(str_reference_member, (int)member->name, (int)requirement_text);
        }
      }
    }
  }
  return result;
}
