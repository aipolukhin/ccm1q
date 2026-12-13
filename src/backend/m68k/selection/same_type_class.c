#include "compiler_abi.h"
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);

int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second)
{
  int result;
  SdsTypeDescriptor *first_descriptor;
  int type_class;

  type_class = backend_type_class(first);
  if ( type_class != backend_type_class(second) )
    return 0;
  switch ( type_class )
  {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 20:
    case 21:
    case 31:
      result = 1;
      break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
      result = 0;
      break;
    case 19:
      first_descriptor = struct_descriptor(first);
      result = struct_descriptor(second) == first_descriptor;
      break;
    default:
      return 0;
  }
  return result;
}
