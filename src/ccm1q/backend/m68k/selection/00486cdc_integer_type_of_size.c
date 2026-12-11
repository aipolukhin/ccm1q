/* 00486cdc integer_type_of_size (READ: the signed or unsigned integer type header of a byte size (char, short, int, long tables 004b4b48..)) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate signed_char_type_header __asm__("DAT_004b4b48");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern _UNKNOWN short_type_header __asm__("DAT_004b4b58");
extern _UNKNOWN unsigned_short_type_header __asm__("DAT_004b4b60");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern _UNKNOWN unsigned_int_type_header __asm__("DAT_004b4b70");
extern __int16 short_type_width __asm__("DAT_004bdb86");
extern _DWORD long_type_header[2] __asm__("DAT_004b4b78");
extern _UNKNOWN unsigned_long_type_header __asm__("DAT_004b4b80");
extern __int16 int_type_width __asm__("DAT_004bdb88");
SdsTypeHeaderCandidate *__cdecl integer_type_of_size(int object_size, int signed_requested) __asm__("FUN_00486cdc");

SdsTypeHeaderCandidate *__cdecl integer_type_of_size(int object_size, int signed_requested)
{
  if ( int_type_width >= object_size )
  {
    if ( short_type_width >= object_size )
    {
      if ( char_type_width >= object_size )
      {
        if ( signed_requested )
          return &signed_char_type_header;
        else
          return &shift_count_type;
      }
      else if ( signed_requested )
      {
        return (SdsTypeHeaderCandidate *)&short_type_header;
      }
      else
      {
        return (SdsTypeHeaderCandidate *)&unsigned_short_type_header;
      }
    }
    else if ( signed_requested )
    {
      return (SdsTypeHeaderCandidate *)int_type_header;
    }
    else
    {
      return (SdsTypeHeaderCandidate *)&unsigned_int_type_header;
    }
  }
  else if ( signed_requested )
  {
    return (SdsTypeHeaderCandidate *)long_type_header;
  }
  else
  {
    return (SdsTypeHeaderCandidate *)&unsigned_long_type_header;
  }
}
