#include "compiler_abi.h"
#include "symbol_kinds.h"

int backend_type_class(SdsTypeHeader *type_header);
char alias_access_kind(int object_address, SdsTypeHeader *type_header)
{
  int type_class;
  bool has_first_access_flag;
  char access_class;

  const SdsSourceVariableAnalysis *object = (const SdsSourceVariableAnalysis *)object_address;
  if ( object->flags & (SDS_SYMBOL_LOCAL_OBJECT | SDS_SYMBOL_FORMAL_PARAMETER) )
  {
    has_first_access_flag = (object->flags & SDS_SYMBOL_LOCAL_OBJECT) != 0;
    switch ( backend_type_class(type_header) )
    {
      case 2:
      case 3:
        access_class = 0;
        break;
      case 4:
      case 5:
        access_class = 1;
        break;
      case 6:
      case 7:
        access_class = 2;
        break;
      case 8:
        access_class = 3;
        break;
      case 9:
        access_class = 4;
        break;
      case 10:
      case 20:
        access_class = 5;
        break;
      case 11:
      case 21:
        access_class = 6;
        break;
      default:
        access_class = 1;
        break;
    }
    return access_class & 7 | (8 * has_first_access_flag);
  }
  else
  {
    type_class = backend_type_class(type_header);
    if ( type_class >= 20 && type_class <= 21 )
      return 17;
    else
      return 16;
  }
}
