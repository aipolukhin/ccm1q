#include "compiler_abi.h"
#include "options_file.h"

/* Original 512-byte pair table is followed directly by the live source header.
   The extra pair view preserves the original boundary-alias error path at index64. */
  typedef union ccm_type_rows_frame520 { unsigned int slots[130]; struct { unsigned int rows[128]; SdsTypeHeader source; } physical; } ccm_type_rows_frame520;
  typedef char frame520_size[(sizeof(ccm_type_rows_frame520)==520)?1:-1];
  typedef char frame_source512[(__builtin_offsetof(ccm_type_rows_frame520,physical.source)==512)?1:-1];

extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int cxx_scope_qualifier;
extern int cxx_lookup_pending;
extern int cxx_destructor_seen;
extern void __cdecl parse_declarator(int, unsigned int *, int, int);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_member_function_scope(const SdsDerivationEntry *, int);
extern void __cdecl cxx_bind_member_function_type(SdsTypeHeader *, SdsSymbol *);
extern unsigned int __cdecl unmark_parameters(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_type_declaration_nested_too_deep[];
extern short ccm_type_widths[];
extern char str_functions_cannot_return_arrays[];
extern char str_functions_cannot_return_function[];
extern char str_total_array_size_is_too_large[];
extern char str_arrays_of_functions_not_allowed[];
extern char str_array_of_references_not_allowed[];
extern char str_pointer_to_reference_not_allowed[];
extern char str_reference_to_reference_not_allow[];
extern int __cdecl member_function_pointer_bytes(const SdsTypeDescriptor *descriptor);
extern int __cdecl member_pointer_bytes(SdsTypeDescriptor *descriptor);
extern short function_pointer_width;
extern short data_pointer_width;
extern int *__cdecl allocate_derivation_table(int *, short);
extern void *derivation_cache[];
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size);
extern int __cdecl slot_flag_or_empty(int);
int __cdecl parse_declared_type(unsigned int *specifier_type, int declared_type, int declarator_flags);

int __cdecl parse_declared_type(unsigned int *specifier_type, int declared_type, int declarator_flags)
{
  int derivation_kind;
  unsigned int function_descriptor_word;
  SdsTypeDescriptor *member_descriptor_word;
  unsigned int base_word;
  int scratch_index;
  unsigned int bit_field_mode_word;
  SdsTypeDescriptor *aggregate_descriptor;
  int previous_scratch; // kr08_4
  int base_is_aggregate;
  int cache_key;
  int array_bytes;
  SdsTypeHeader destination;
  int row_count;
  int declarator_rows;
  SdsTypeDescriptor *descriptor;
  ccm_type_rows_frame520 frame;
  int row_index;
  int element_bytes;

  row_count = 0;
  copy_words8((unsigned int *)&frame.physical.source, specifier_type);
  if ( compiler_options.dialect )
  {
    cxx_scope_qualifier = 0;
    cxx_lookup_pending = cxx_destructor_seen;
    cxx_destructor_seen = 0;
  }
  parse_declarator((int)frame.slots, (unsigned int *)&row_count, 64, declarator_flags);
  declarator_rows = row_count;
  while ( frame.physical.source.derivation_count )
  {
    if ( row_count <= 64 )
    {
      derivation_kind = ccm_derivation_kind(&frame.physical.source);
      frame.slots[2 * row_count] = derivation_kind;
      if ( frame.slots[2 * row_count] == 2 )
      {
        if ( compiler_options.dialect && !row_count )
        {
          SdsSymbol *member_function_owner = cxx_member_function_scope((const SdsDerivationEntry *)frame.slots, 0);
          if ( member_function_owner )
            cxx_bind_member_function_type(&frame.physical.source, member_function_owner);
        }
        unmark_parameters(&frame.physical.source);
        function_descriptor_word = ccm_function_descriptor(&frame.physical.source);
        frame.slots[2 * row_count + 1] = function_descriptor_word;
      }
      else if ( (frame.slots[2 * row_count] & 0x10) != 0 )
      {
        member_descriptor_word = struct_descriptor(&frame.physical.source);
        frame.slots[2 * row_count + 1] = (unsigned int)(void *)member_descriptor_word;
      }
      else
      {
        if ( (frame.slots[2 * row_count] & 4) != 0 )
        {
          ccm_header_base_step(&frame.physical.source, &destination);
          base_word = ccm_function_descriptor(&destination);
        }
        else
        {
          base_word = ccm_header_mode_word(&frame.physical.source);
        }
        frame.slots[2 * row_count + 1] = base_word;
      }
    }
    else
    {
      ccm_raw_template_message(str_type_declaration_nested_too_deep);
      --row_count;
    }
    ccm_header_base_step(&frame.physical.source, &frame.physical.source);
    ++row_count;
  }
  *(unsigned char *)declared_type = *(unsigned char *)specifier_type;
  element_bytes = ccm_type_widths[*(unsigned char *)specifier_type & 0xF];
  scratch_index = *(unsigned char *)specifier_type;
  CCM1Q_LOW_U8(scratch_index) = scratch_index & 0xF;
  if ( (unsigned char)scratch_index >= 9u )
  {
    scratch_index = *(unsigned char *)specifier_type;
    CCM1Q_LOW_U8(scratch_index) = scratch_index & 0xF;
    if ( (unsigned char)scratch_index <= 0xCu )
    {
      if ( row_count > 64 )
      {
        --row_count;
        ccm_raw_template_message(str_type_declaration_nested_too_deep);
      }
      frame.slots[2 * row_count] = 0;
      if ( (*(unsigned char *)specifier_type & 0xF) == 0xB )
      {
        bit_field_mode_word = ccm_header_mode_word(&frame.physical.source);
        scratch_index = row_count;
        frame.slots[2 * row_count + 1] = bit_field_mode_word;
        element_bytes = 0;
      }
      else
      {
        aggregate_descriptor = struct_descriptor(&frame.physical.source);
        scratch_index = row_count;
        frame.slots[2 * row_count + 1] = (unsigned int)(void *)aggregate_descriptor;
        if ( frame.slots[2 * row_count + 1] )
          element_bytes = *(unsigned int *)(frame.slots[2 * row_count + 1] + 4);
        else
          element_bytes = 0;
      }
    }
  }
  for ( row_index = row_count - 1; row_index >= 0; --row_index )
  {
    previous_scratch = scratch_index;
    scratch_index = 0;
    switch ( frame.slots[2 * row_index] )
    {
      case 2:
        if ( row_index )
        {
          if ( frame.slots[2 * row_index - 2] == 3 )
          {
            ccm_raw_template_message(str_functions_cannot_return_arrays);
            frame.slots[2 * row_index - 2] = 0;
          }
          else if ( frame.slots[2 * row_index - 2] == 2 )
          {
            element_bytes = 0;
            ccm_raw_template_message(str_functions_cannot_return_function);
          }
        }
        break;
      case 3:
        if ( row_index < declarator_rows )
        {
          array_bytes = element_bytes * frame.slots[2 * row_index + 1];
          if ( array_bytes
            && (array_bytes < 0
             || element_bytes > array_bytes
             || (signed int)frame.slots[2 * row_index + 1] > (signed int)array_bytes
             || frame.slots[2 * row_index + 1] != array_bytes / element_bytes) )
          {
            ccm_raw_template_message(str_total_array_size_is_too_large);
            array_bytes = 1;
          }
          element_bytes = array_bytes;
          scratch_index = row_index;
          frame.slots[2 * row_index + 1] = array_bytes;
        }
        else
        {
          element_bytes = frame.slots[2 * row_index + 1];
        }
        if ( row_index && frame.slots[2 * row_index - 2] == 2 )
          ccm_raw_template_message(str_arrays_of_functions_not_allowed);
        break;
      case 8:
      case 9:
      case 0xA:
      case 0xB:
        if ( row_index )
        {
          if ( frame.slots[2 * row_index - 2] == 3 )
          {
            ccm_raw_template_message(str_array_of_references_not_allowed);
            frame.slots[2 * row_index] ^= 0xCu;
          }
          else if ( (*(unsigned char *)&frame.slots[2 * row_index - 2] & 0x14) != 0 )
          {
            ccm_raw_template_message(str_pointer_to_reference_not_allowed);
            frame.slots[2 * row_index] ^= 0xCu;
          }
          else if ( (*(unsigned char *)&frame.slots[2 * row_index - 2] & 8) != 0 )
          {
            ccm_raw_template_message(str_reference_to_reference_not_allow);
            frame.slots[2 * row_index] ^= 0xCu;
            frame.slots[2 * row_index - 2] ^= 0xCu;
          }
        }
        goto select_pointer_width;
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
        descriptor = (SdsTypeDescriptor *)frame.slots[2 * row_index + 1];
        if ( row_index + 1 < row_count && frame.slots[2 * row_index + 2] == 2 )
          element_bytes = member_function_pointer_bytes(descriptor);
        else
          element_bytes = member_pointer_bytes(descriptor);
        break;
      default:
        scratch_index = previous_scratch;
select_pointer_width:
        if ( row_index + 1 < row_count && frame.slots[2 * row_index + 2] == 2 )
          element_bytes = function_pointer_width;
        else
          element_bytes = data_pointer_width;
        break;
    }
  }
  *(unsigned char *)(declared_type + 1) = row_count;
  *(unsigned short *)(declared_type + 2) = 0;
  base_is_aggregate = (*(unsigned char *)declared_type & 0xFu) >= 9 && (*(unsigned char *)declared_type & 0xFu) <= 0xC;
  row_index = base_is_aggregate + row_count;
  if ( base_is_aggregate + row_count )
  {
    if ( row_index <= 2 && slot_flag_or_empty((int)frame.slots) && (row_index == 1 || slot_flag_or_empty((int)(frame.slots + 2))) )
    {
      cache_key = frame.slots[0];
      if ( row_index == 2 )
        cache_key = (16 * frame.slots[2]) | frame.slots[0];
      if ( !derivation_cache[cache_key] )
      {
        allocate_derivation_table((int *)derivation_cache + cache_key, row_index);
        lib_memcpy(derivation_cache[cache_key], frame.slots, 8 * row_index);
      }
      *(unsigned int *)(declared_type + 4) = (unsigned int)derivation_cache[cache_key];
    }
    else
    {
      allocate_derivation_table((int *)(declared_type + 4), row_index);
      lib_memcpy(*(void **)(declared_type + 4), frame.slots, 8 * row_index);
    }
  }
  return declarator_rows;
}
