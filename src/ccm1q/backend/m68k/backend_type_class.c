/* Determine the backend class from the base kind, storage size, signedness and pointer
 * derivations. */
#include "compiler_abi.h"
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_tcode[];
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
int __cdecl backend_type_class(SdsTypeHeader *type_header);

int __cdecl backend_type_class(SdsTypeHeader *type_header)
{
  int base_kind;
  int result;
  int invalid_kind;
  int integer_bytes;
  int pointer_bytes;
  int bit_field_bytes;

  base_kind = type_base_code(type_header);
  if ( base_kind > 256 )
  {
    if ( base_kind == 512 )
    {
      return 12;
    }
    else if ( base_kind == 768 )
    {
      return 31;
    }
    else
    {
report_invalid_type_kind:
      invalid_kind = type_base_code(type_header);
      return ccm1q_table_failure(str_tcode, invalid_kind);
    }
  }
  else if ( base_kind == 256 )
  {
    if ( derivation_has_kind16(type_header) )
    {
      return 19;
    }
    else
    {
      pointer_bytes = backend_type_size_bytes(type_header);
      if ( derivation_kind_at(type_header, 1) == 2 )
      {
        if ( pointer_bytes == 4 )
          return 21;
        else
          return 20;
      }
      else if ( pointer_bytes == 4 )
      {
        return 11;
      }
      else
      {
        return 10;
      }
    }
  }
  else
  {
    switch ( base_kind )
    {
      case 1:
        return 1;
      case 2:
      case 3:
      case 4:
      case 5:
        integer_bytes = ccm_type_widths[base_kind];
        goto classify_integer_width;
      case 6:
      case 7:
      case 8:
        if ( ccm_type_widths[base_kind] == 4 )
          return 8;
        else
          return 9;
      case 9:
        integer_bytes = backend_type_size_bytes(type_header);
classify_integer_width:
        if ( (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
        {
          if ( integer_bytes == 4 )
          {
            result = 7;
          }
          else if ( integer_bytes == 2 )
          {
            result = 5;
          }
          else
          {
            result = 3;
          }
        }
        else if ( integer_bytes == 4 )
        {
          result = 6;
        }
        else if ( integer_bytes == 2 )
        {
          result = 4;
        }
        else
        {
          result = 2;
        }
        break;
      case 10:
        result = 19;
        break;
      case 11:
        bit_field_bytes = (unsigned char)ccm_header_mode_word(type_header);
        if ( (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
        {
          if ( bit_field_bytes == 4 )
          {
            result = 18;
          }
          else if ( bit_field_bytes == 2 )
          {
            result = 17;
          }
          else
          {
            result = 16;
          }
        }
        else if ( bit_field_bytes == 4 )
        {
          result = 15;
        }
        else if ( bit_field_bytes == 2 )
        {
          result = 14;
        }
        else
        {
          result = 13;
        }
        break;
      default:
        goto report_invalid_type_kind;
    }
  }
  return result;
}
