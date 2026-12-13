/* The nominal byte's high bit at +0x07 skips the explicit parameter-list encoding. */
#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern unsigned int __cdecl encode_class_name(SdsTypeDescriptor *, int, int, int);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_this_7[];
int __cdecl encode_argument_types(SdsSymbol *function_record, int buffer_address, int cursor_offset, int buffer_size, int require_formals);

int __cdecl encode_argument_types(SdsSymbol *function_record, int buffer_address, int cursor_offset, int buffer_size, int require_formals)
{
  SdsTypeDescriptor *underlying_class;
  signed int array_extent_bytes;
  SdsTypeDescriptor *member_pointer_class;
  unsigned int nested_function;
  char include_array_extent;
  SdsTypeHeader destination;
  int kind_qualifiers;
  unsigned int array_length;
  SdsSymbol *implicit_object_parameter;
  int derivation_kind;
  SdsTypeHeader source;
  SdsSymbol *parameter;
  SdsSymbol *cursor;
  int extent_offset;

  if ( cursor_offset < 0 )
    return -1;
  if ( (function_record->parameter_flags & SDS_NOMINAL_UNCHECKED_PARAMETERS) == 0 )
  {
    implicit_object_parameter = 0;
    cursor = function_record;
    while ( 1 )
    {
      next_parameter_record(&cursor, &cursor);
      if ( !cursor )
        break;
      parameter = cursor;
      if ( cursor->record_class == SDS_SYMBOL_FORMAL_END )
        break;
      if ( compiler_options.dialect && !lib_strcmp(parameter->name, ccm1q_ref_text_this_7) )
      {
        implicit_object_parameter = cursor;
      }
      else
      {
        kind_qualifiers = parameter->type_header.kind_qualifiers;
        if ( (kind_qualifiers & 0x10) != 0 && (kind_qualifiers & 0xF) == 2 )
          kind_qualifiers ^= 0xFu;
        if ( parameter->type_header.derivation_count )
          kind_qualifiers |= 0x10u;
        else
          kind_qualifiers &= ~0x10u;
        if ( cursor_offset + 1 > buffer_size )
          return -1;
        *(unsigned char *)(cursor_offset + buffer_address) = kind_qualifiers;
        ++cursor_offset;
        if ( (kind_qualifiers & 0xFu) >= 9 && ((kind_qualifiers & 0xFu) <= 0xA || (kind_qualifiers & 0xF) == 0xC) )
        {
          copy_words8(&source, &parameter->type_header.kind_qualifiers);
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
          copy_words8(&source, &cursor->type_header.kind_qualifiers);
          while ( 1 )
          {
            derivation_kind = ccm_derivation_kind(&source);
            if ( !derivation_kind )
              break;
            if ( (derivation_kind & 0x18) != 0 )
            {
              if ( cursor_offset + 1 > buffer_size )
                return -1;
              *(unsigned char *)(cursor_offset + buffer_address) = 1;
              ++cursor_offset;
            }
            if ( cursor_offset + 1 > buffer_size )
              return -1;
            *(unsigned char *)(cursor_offset + buffer_address) = derivation_kind;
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
              *(unsigned char *)(cursor_offset + buffer_address) = (array_length >> 21) & 0x7F;
              extent_offset = cursor_offset + 1;
              *(unsigned char *)(extent_offset + buffer_address) = (array_length >> 14) & 0x7F;
              *(unsigned char *)(++extent_offset + buffer_address) = (array_length >> 7) & 0x7F;
              *(unsigned char *)(extent_offset + 1 + buffer_address) = array_length & 0x7F;
              cursor_offset = extent_offset + 2;
              include_array_extent = 1;
            }
            else if ( (derivation_kind & 8) != 0 )
            {
              if ( cursor_offset + 1 > buffer_size )
                return -1;
              *(unsigned char *)(cursor_offset + buffer_address) = 0;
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
          *(unsigned char *)(cursor_offset + buffer_address) = 0;
          ++cursor_offset;
        }
      }
    }
    if ( cursor && cursor->record_class == SDS_SYMBOL_FORMAL_END && cursor_offset + 1 <= buffer_size )
    {
      kind_qualifiers = 0;
      if ( implicit_object_parameter )
      {
        kind_qualifiers = implicit_object_parameter->type_header.kind_qualifiers & 0xC0 | 0xB;
        if ( kind_qualifiers == 11 )
          kind_qualifiers = 0;
      }
      if ( (cursor->formal_parameter_flags & 1) != 0 )
        *(unsigned char *)(cursor_offset + buffer_address) = kind_qualifiers | 0x20;
      else
        *(unsigned char *)(cursor_offset + buffer_address) = kind_qualifiers;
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
    *(unsigned char *)(cursor_offset + buffer_address) = 0;
    return cursor_offset + 1;
  }
  else
  {
    return -1;
  }
}
