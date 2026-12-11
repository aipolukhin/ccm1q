/* 00486135. Determine the backend class from the base kind, storage size, signedness and pointer
 * derivations. */
#include "ccm1q_raw.h"
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_tcode[] __asm__("s_tcode_%d_004b4bc8");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");

int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header)
{
  int base_kind; // eax
  int result; // eax
  int invalid_kind; // eax
  int integer_bytes; // [esp+10h] [ebp-Ch]
  int pointer_bytes; // [esp+10h] [ebp-Ch]
  int bit_field_bytes; // [esp+14h] [ebp-8h]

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
LABEL_42:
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
        goto LABEL_5;
      case 6:
      case 7:
      case 8:
        if ( ccm_type_widths[base_kind] == 4 )
          return 8;
        else
          return 9;
      case 9:
        integer_bytes = backend_type_size_bytes(type_header);
LABEL_5:
        if ( (type_header->kind_qualifiers & 0x20) != 0 )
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
        bit_field_bytes = (unsigned __int8)ccm_header_mode_word(type_header);
        if ( (type_header->kind_qualifiers & 0x20) != 0 )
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
        goto LABEL_42;
    }
  }
  return result;
}
