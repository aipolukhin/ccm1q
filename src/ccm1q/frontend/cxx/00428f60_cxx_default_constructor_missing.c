/* 00428f60 cxx_default_constructor_missing (READ: IDA. Searches constructor overloads for one callable with no explicit arguments and reports the matched constructor access.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d735");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
int __cdecl cxx_default_constructor_missing(SdsTypeHeaderCandidate *class_type, int *access_out) __asm__("FUN_00428f60");

int __cdecl cxx_default_constructor_missing(SdsTypeHeaderCandidate *class_type, int *access_out)
{
  int encoded_parameter_count;
  int marked_parameters;
  SdsNominalRecordCandidate *virtual_base_list;
  int saved_identifier_first_byte;
  int required_parameter_count;
  SdsNominalRecordCandidate *class_record;
  SdsNominalRecordCandidate *constructor;
  int implicit_parameter_count;

  *access_out = 0;
  class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(class_type);
  constructor = first_constructor_record(class_record);
  if ( !constructor )
    return 0;
  virtual_base_list = cxx_find_virtual_base_list(class_record);
  implicit_parameter_count = virtual_base_list != nullptr;
  saved_identifier_first_byte = identifier_text;
  identifier_text = 0;
  while ( 1 )
  {
    encoded_parameter_count = cxx_count_function_parameters(&marked_parameters, &constructor->type_header_18, 8u);
    required_parameter_count = encoded_parameter_count < 0 ? -(encoded_parameter_count + 1) - marked_parameters : encoded_parameter_count - marked_parameters;
    if ( implicit_parameter_count == required_parameter_count )
      break;
    constructor = cxx_next_same_name_in_scope(constructor, 0);
    if ( !constructor )
    {
      identifier_text = saved_identifier_first_byte;
      return 1;
    }
  }
  if ( (constructor->flags_08 & 0x800) != 0 )
  {
    *access_out = -1;
  }
  else if ( (constructor->flags_08 & 0x1000) != 0 )
  {
    *access_out = 1;
  }
  identifier_text = saved_identifier_first_byte;
  return 0;
}
