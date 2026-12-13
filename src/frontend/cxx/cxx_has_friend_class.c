/* Walks friend-class records and compares their resolved class types by identity. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl cxx_next_friend_class_record(SdsSymbol *cursor);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
int __cdecl cxx_has_friend_class(SdsTypeDescriptor *friend_type, SdsSymbol *friend_scan);

int __cdecl cxx_has_friend_class(SdsTypeDescriptor *friend_type, SdsSymbol *friend_scan)
{
  while ( 1 )
  {
    friend_scan = cxx_next_friend_class_record(friend_scan);
    if ( !friend_scan )
      break;
    if ( struct_descriptor(&friend_scan->type_header) == friend_type )
      return 1;
  }
  return 0;
}
