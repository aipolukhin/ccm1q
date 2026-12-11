/* 00437ce9 parse_declared_type (READ: a declared type from a specifier type and a declarator (parse_declarator): the derivation rows checked (functions returning arrays or functions, arrays of functions, references), array sizes in bytes, a shared table (derivation_cache) for one or two plain rows; the declarator's rows its value (was named parse_cast_declarator)) */
#include "ccm1q_raw.h"

/* Original 512-byte pair table is followed directly by the live source header.
   The extra pair view preserves the original boundary-alias error path at index64. */
  typedef union ccm_type_rows_frame520 { unsigned int slots[130]; struct { unsigned int rows[128]; SdsTypeHeaderCandidate source; } physical; } ccm_type_rows_frame520;
  typedef char frame520_size[(sizeof(ccm_type_rows_frame520)==520)?1:-1];
  typedef char frame_source512[(__builtin_offsetof(ccm_type_rows_frame520,physical.source)==512)?1:-1];

extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int cxx_destructor_seen __asm__("DAT_004bcc84");
extern char opt_50_dialect __asm__("DAT_004be690");
extern void __cdecl parse_declarator(int, _DWORD *, int, int) __asm__("FUN_004387f5");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern SdsNominalRecordCandidate *__cdecl cxx_member_function_scope(const SdsDerivationEntryCandidate *, int) __asm__("FUN_004384da");
extern void __cdecl cxx_bind_member_function_type(SdsTypeHeaderCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_004386b6");
extern unsigned int __cdecl unmark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00435880");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_type_declaration_nested_too_deep[] __asm__("s_type_declaration_nested_too_deep_004a6028");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern char str_functions_cannot_return_arrays[] __asm__("s_functions_cannot_return_arrays_004a60bc");
extern char str_functions_cannot_return_function[] __asm__("s_functions_cannot_return_function_004a60dc");
extern char str_total_array_size_is_too_large[] __asm__("s_total_array_size_is_too_large_004a6100");
extern char str_arrays_of_functions_not_allowed[] __asm__("s_arrays_of_functions_not_allowed_004a6120");
extern char str_array_of_references_not_allowed[] __asm__("s_array_of_references_not_allowed_004a6054");
extern char str_pointer_to_reference_not_allowed[] __asm__("s_pointer_to_reference_not_allowed_004a6074");
extern char str_reference_to_reference_not_allow[] __asm__("s_reference_to_reference_not_allow_004a6098");
extern int __cdecl member_function_pointer_bytes(const SdsTypeDescriptorCandidate *descriptor) __asm__("FUN_0045bce1");
extern int __cdecl member_pointer_bytes(SdsTypeDescriptorCandidate *descriptor) __asm__("FUN_0045bc99");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern int *__cdecl allocate_derivation_table(int *a1, __int16 a2) __asm__("FUN_004297e0");
extern void *derivation_cache[] __asm__("DAT_004b7fc0");
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size) __asm__("FID_conflict:_memcpy__at_004975a0");
extern BOOL __cdecl slot_flag_or_empty(int) __asm__("FUN_0043955b");
int __cdecl parse_declared_type(_DWORD *specifier_type, int declared_type, int declarator_flags) __asm__("FUN_00437ce9");

int __cdecl parse_declared_type(_DWORD *specifier_type, int declared_type, int declarator_flags)
{
  int derivation_kind; // eax
  unsigned int function_descriptor_word; // eax
  SdsTypeDescriptorCandidate *member_descriptor_word; // eax
  unsigned int base_word; // eax
  int scratch_index; // ecx
  unsigned int bit_field_mode_word; // eax
  SdsTypeDescriptorCandidate *aggregate_descriptor; // eax
  int previous_scratch; // kr08_4
  BOOL base_is_aggregate; // [esp+10h] [ebp-238h]
  int cache_key; // [esp+1Ch] [ebp-22Ch]
  int array_bytes; // [esp+20h] [ebp-228h]
  SdsTypeHeaderCandidate destination; // [esp+24h] [ebp-224h] BYREF
  int row_count; // [esp+2Ch] [ebp-21Ch] BYREF
  int declarator_rows; // [esp+30h] [ebp-218h]
  SdsTypeDescriptorCandidate *descriptor; // [esp+34h] [ebp-214h]
  ccm_type_rows_frame520 frame;
  int row_index; // [esp+240h] [ebp-8h]
  int element_bytes; // [esp+244h] [ebp-4h]

  row_count = 0;
  copy_words8((_DWORD *)&frame.physical.source, specifier_type);
  if ( opt_50_dialect )
  {
    cxx_scope_qualifier = 0;
    cxx_lookup_pending = cxx_destructor_seen;
    cxx_destructor_seen = 0;
  }
  parse_declarator((int)frame.slots, (_DWORD *)&row_count, 64, declarator_flags);
  declarator_rows = row_count;
  while ( frame.physical.source.derivation_count )
  {
    if ( row_count <= 64 )
    {
      derivation_kind = ccm_derivation_kind(&frame.physical.source);
      frame.slots[2 * row_count] = derivation_kind;
      if ( frame.slots[2 * row_count] == 2 )
      {
        if ( opt_50_dialect && !row_count )
        {
          SdsNominalRecordCandidate *member_function_owner = cxx_member_function_scope((const SdsDerivationEntryCandidate *)frame.slots, 0);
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
  *(_BYTE *)declared_type = *(_BYTE *)specifier_type;
  element_bytes = ccm_type_widths[*(_BYTE *)specifier_type & 0xF];
  scratch_index = *(unsigned __int8 *)specifier_type;
  LOBYTE(scratch_index) = scratch_index & 0xF;
  if ( (unsigned __int8)scratch_index >= 9u )
  {
    scratch_index = *(unsigned __int8 *)specifier_type;
    LOBYTE(scratch_index) = scratch_index & 0xF;
    if ( (unsigned __int8)scratch_index <= 0xCu )
    {
      if ( row_count > 64 )
      {
        --row_count;
        ccm_raw_template_message(str_type_declaration_nested_too_deep);
      }
      frame.slots[2 * row_count] = 0;
      if ( (*(_BYTE *)specifier_type & 0xF) == 0xB )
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
          element_bytes = *(_DWORD *)(frame.slots[2 * row_count + 1] + 4);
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
             || (signed __int32)frame.slots[2 * row_index + 1] > (signed __int32)array_bytes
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
          else if ( (*(_BYTE *)&frame.slots[2 * row_index - 2] & 0x14) != 0 )
          {
            ccm_raw_template_message(str_pointer_to_reference_not_allowed);
            frame.slots[2 * row_index] ^= 0xCu;
          }
          else if ( (*(_BYTE *)&frame.slots[2 * row_index - 2] & 8) != 0 )
          {
            ccm_raw_template_message(str_reference_to_reference_not_allow);
            frame.slots[2 * row_index] ^= 0xCu;
            frame.slots[2 * row_index - 2] ^= 0xCu;
          }
        }
        goto LABEL_44;
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
        descriptor = (SdsTypeDescriptorCandidate *)frame.slots[2 * row_index + 1];
        if ( row_index + 1 < row_count && frame.slots[2 * row_index + 2] == 2 )
          element_bytes = member_function_pointer_bytes(descriptor);
        else
          element_bytes = member_pointer_bytes(descriptor);
        break;
      default:
        scratch_index = previous_scratch;
LABEL_44:
        if ( row_index + 1 < row_count && frame.slots[2 * row_index + 2] == 2 )
          element_bytes = ptrf_option;
        else
          element_bytes = ccm_internal_object_unit;
        break;
    }
  }
  *(_BYTE *)(declared_type + 1) = row_count;
  *(_WORD *)(declared_type + 2) = 0;
  base_is_aggregate = (*(_BYTE *)declared_type & 0xFu) >= 9 && (*(_BYTE *)declared_type & 0xFu) <= 0xC;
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
      *(_DWORD *)(declared_type + 4) = (unsigned int)derivation_cache[cache_key];
    }
    else
    {
      allocate_derivation_table((int *)(declared_type + 4), row_index);
      lib_memcpy(*(void **)(declared_type + 4), frame.slots, 8 * row_index);
    }
  }
  return declarator_rows;
}
