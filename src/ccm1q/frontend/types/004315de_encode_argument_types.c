/* 004315de encode_argument_types (READ: a function's argument types encoded into the name buffer (the length, -1 past its size)) */
/* IDA 004315de. The nominal byte's high bit at +0x07 skips the explicit parameter-list encoding. */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern _DWORD __cdecl encode_class_name(SdsTypeDescriptorCandidate *, int, int, int) __asm__("FUN_00431af0");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a5a64[] __asm__("DAT_004a5a64");
int __cdecl encode_argument_types(SdsNominalRecordCandidate *function_record, int buffer_address, int cursor_offset, int buffer_size, int require_formals) __asm__("FUN_004315de");

int __cdecl encode_argument_types(SdsNominalRecordCandidate *function_record, int buffer_address, int cursor_offset, int buffer_size, int require_formals)
{
  SdsTypeDescriptorCandidate *underlying_class; // eax
  signed int array_extent_bytes; // ebx
  SdsTypeDescriptorCandidate *member_pointer_class; // eax
  unsigned int nested_function; // eax
  char include_array_extent; // [esp+14h] [ebp-2Ch]
  SdsTypeHeaderCandidate destination; // [esp+18h] [ebp-28h] BYREF
  int kind_qualifiers; // [esp+20h] [ebp-20h]
  unsigned int array_length; // [esp+24h] [ebp-1Ch]
  SdsNominalRecordCandidate *implicit_object_parameter; // [esp+28h] [ebp-18h]
  int derivation_kind; // [esp+2Ch] [ebp-14h]
  SdsTypeHeaderCandidate source; // [esp+30h] [ebp-10h] BYREF
  SdsNominalRecordCandidate *parameter; // [esp+38h] [ebp-8h]
  SdsNominalRecordCandidate *cursor; // [esp+3Ch] [ebp-4h] BYREF
  int extent_offset; // [esp+50h] [ebp+10h]

  if ( cursor_offset < 0 )
    return -1;
  if ( (function_record->unknown_07 & 0x80u) == 0 )
  {
    implicit_object_parameter = nullptr;
    cursor = function_record;
    while ( 1 )
    {
      next_parameter_record(&cursor, &cursor);
      if ( !cursor )
        break;
      parameter = cursor;
      if ( cursor->record_class_14 == 115 )
        break;
      if ( opt_50_dialect && !lib_strcmp(parameter->name_prefix_30, ccm1q_ref_004a5a64) )
      {
        implicit_object_parameter = cursor;
      }
      else
      {
        kind_qualifiers = parameter->type_header_18.kind_qualifiers;
        if ( (kind_qualifiers & 0x10) != 0 && (kind_qualifiers & 0xF) == 2 )
          kind_qualifiers ^= 0xFu;
        if ( parameter->type_header_18.derivation_count )
          kind_qualifiers |= 0x10u;
        else
          kind_qualifiers &= ~0x10u;
        if ( cursor_offset + 1 > buffer_size )
          return -1;
        *(_BYTE *)(cursor_offset + buffer_address) = kind_qualifiers;
        ++cursor_offset;
        if ( (kind_qualifiers & 0xFu) >= 9 && ((kind_qualifiers & 0xFu) <= 0xA || (kind_qualifiers & 0xF) == 0xC) )
        {
          copy_words8(&source, &parameter->type_header_18.kind_qualifiers);
          while ( source.derivation_count )
            ccm_header_base_step(&source, &source);
          underlying_class = struct_descriptor(&source);
          cursor_offset = encode_class_name(underlying_class, buffer_address, cursor_offset, buffer_size);
          if ( cursor_offset < 0 )
            return -1;
        }
        if ( (kind_qualifiers & 0x10) != 0 )
        {
          include_array_extent = 0;
          copy_words8(&source, &cursor->type_header_18.kind_qualifiers);
          while ( 1 )
          {
            derivation_kind = ccm_derivation_kind(&source);
            if ( !derivation_kind )
              break;
            if ( (derivation_kind & 0x18) != 0 )
            {
              if ( cursor_offset + 1 > buffer_size )
                return -1;
              *(_BYTE *)(cursor_offset + buffer_address) = 1;
              ++cursor_offset;
            }
            if ( cursor_offset + 1 > buffer_size )
              return -1;
            *(_BYTE *)(cursor_offset + buffer_address) = derivation_kind;
            ++cursor_offset;
            if ( (derivation_kind & 4) != 0 )
            {
              include_array_extent = 1;
            }
            else if ( derivation_kind == 3 )
            {
              if ( cursor_offset + 4 > buffer_size )
                return -1;
              ccm_header_base_step(&source, &destination);
              if ( include_array_extent )
              {
                array_extent_bytes = ccm_header_mode_word(&source);
                array_length = array_extent_bytes / backend_type_size_bytes(&destination);
              }
              else
              {
                array_length = 0;
              }
              *(_BYTE *)(cursor_offset + buffer_address) = (array_length >> 21) & 0x7F;
              extent_offset = cursor_offset + 1;
              *(_BYTE *)(extent_offset + buffer_address) = (array_length >> 14) & 0x7F;
              *(_BYTE *)(++extent_offset + buffer_address) = (array_length >> 7) & 0x7F;
              *(_BYTE *)(extent_offset + 1 + buffer_address) = array_length & 0x7F;
              cursor_offset = extent_offset + 2;
              include_array_extent = 1;
            }
            else if ( (derivation_kind & 8) != 0 )
            {
              if ( cursor_offset + 1 > buffer_size )
                return -1;
              *(_BYTE *)(cursor_offset + buffer_address) = 0;
              ++cursor_offset;
              include_array_extent = 1;
            }
            else if ( (derivation_kind & 0x10) != 0 )
            {
              member_pointer_class = struct_descriptor(&source);
              cursor_offset = encode_class_name(member_pointer_class, buffer_address, cursor_offset, buffer_size);
              if ( cursor_offset < 0 )
                return -1;
              include_array_extent = 1;
            }
            else
            {
              nested_function = ccm_function_descriptor(&source);
              cursor_offset = encode_argument_types(nested_function, buffer_address, cursor_offset, buffer_size, require_formals);
              if ( cursor_offset < 0 )
                return -1;
              include_array_extent = 0;
            }
            ccm_header_base_step(&source, &source);
          }
          if ( cursor_offset + 1 > buffer_size )
            return -1;
          *(_BYTE *)(cursor_offset + buffer_address) = 0;
          ++cursor_offset;
        }
      }
    }
    if ( cursor && cursor->record_class_14 == 115 && cursor_offset + 1 <= buffer_size )
    {
      kind_qualifiers = 0;
      if ( implicit_object_parameter )
      {
        kind_qualifiers = implicit_object_parameter->type_header_18.kind_qualifiers & 0xC0 | 0xB;
        if ( kind_qualifiers == 11 )
          kind_qualifiers = 0;
      }
      if ( (cursor->flags_04 & 1) != 0 )
        *(_BYTE *)(cursor_offset + buffer_address) = kind_qualifiers | 0x20;
      else
        *(_BYTE *)(cursor_offset + buffer_address) = kind_qualifiers;
      return cursor_offset + 1;
    }
    else
    {
      return -1;
    }
  }
  else if ( require_formals == 1 )
  {
    return -1;
  }
  else if ( cursor_offset + 1 <= buffer_size )
  {
    *(_BYTE *)(cursor_offset + buffer_address) = 0;
    return cursor_offset + 1;
  }
  else
  {
    return -1;
  }
}
