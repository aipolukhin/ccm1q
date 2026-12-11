/* 00486d8f enum_kind_code (READ: an enumeration's integer code by its descriptor size (00486c62), int when none) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl integer_class_of_size(int object_size) __asm__("FUN_00486c62");
int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");

int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header)
{
  SdsTypeDescriptorCandidate *enum_descriptor; // [esp+Ch] [ebp-8h]
  int underlying_kind; // [esp+10h] [ebp-4h]

  if ( opt_50_dialect )
    enum_descriptor = struct_descriptor(type_header);
  else
    enum_descriptor = complete_struct_descriptor(type_header);
  underlying_kind = integer_class_of_size(enum_descriptor->size_04);
  if ( underlying_kind )
    return underlying_kind;
  else
    return 4;
}
