#include "compiler_abi.h"
extern SdsTypeHeader signed_char_type_header;
extern SdsTypeHeader shift_count_type;
extern char short_type_header;
extern char unsigned_short_type_header;
extern short char_type_width;
extern unsigned int int_type_header[2];
extern char unsigned_int_type_header;
extern short short_type_width;
extern unsigned int long_type_header[2];
extern char unsigned_long_type_header;
extern short int_type_width;
SdsTypeHeader *__cdecl integer_type_of_size(int object_size, int signed_requested);

SdsTypeHeader *__cdecl integer_type_of_size(int object_size, int signed_requested)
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
        return (SdsTypeHeader *)&short_type_header;
      }
      else
      {
        return (SdsTypeHeader *)&unsigned_short_type_header;
      }
    }
    else if ( signed_requested )
    {
      return (SdsTypeHeader *)int_type_header;
    }
    else
    {
      return (SdsTypeHeader *)&unsigned_int_type_header;
    }
  }
  else if ( signed_requested )
  {
    return (SdsTypeHeader *)long_type_header;
  }
  else
  {
    return (SdsTypeHeader *)&unsigned_long_type_header;
  }
}
