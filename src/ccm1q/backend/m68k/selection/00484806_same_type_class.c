/* 00484806 same_type_class (READ: backend_type_class of both equal (class 19: the same 00486495 record; 13-18 never)) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");

int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second)
{
  int result; // eax
  SdsTypeDescriptorCandidate *first_descriptor; // [esp+14h] [ebp-Ch]
  int type_class; // [esp+1Ch] [ebp-4h]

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
