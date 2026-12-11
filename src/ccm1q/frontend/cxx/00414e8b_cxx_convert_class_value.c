/* 00414e8b cxx_convert_class_value (READ: a class value converted to the target type by a conversion operator: conversion_kind 8, conversion_class_test (class_object_or_reference of the target), conversion_target_type copied, convert_by_conversion_operator over the class with the member test 004175e8; 0 none, else the node converted (backend_convert_expression_type unless kind 1) and 6 (kind 4) or 5. In C it returns 0: find_conversion_operator finds no member. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int conversion_kind __asm__("DAT_004b717c");
extern int conversion_class_test __asm__("DAT_004b7168");
extern BOOL __cdecl class_object_or_reference(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_00417813");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD conversion_target_type[2] __asm__("DAT_004b7180");
extern int __cdecl convert_by_conversion_operator(int, int, SdsNodeCandidate **, _BYTE *) __asm__("FUN_004641bc");
extern int __cdecl cxx_rank_conversion_operator(SdsNominalRecordCandidate *conversion_operator) __asm__("FUN_004175e8");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **node_slot) __asm__("FUN_00414e8b");

int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **node_slot)
{
  SdsTypeDescriptorCandidate *class_descriptor; // [esp+Ch] [ebp-4h]

  class_descriptor = struct_descriptor(type_header);
  conversion_kind = 8;
  conversion_class_test = class_object_or_reference(target_type, 0);
  copy_words8(conversion_target_type, target_type);
  if ( !convert_by_conversion_operator((int)class_descriptor, (int)cxx_rank_conversion_operator, node_slot, nullptr) )
    return 0;
  if ( node_slot && conversion_kind != 1 )
    *node_slot = backend_convert_expression_type(*node_slot, target_type);
  if ( conversion_kind == 4 )
    return 6;
  else
    return 5;
}
