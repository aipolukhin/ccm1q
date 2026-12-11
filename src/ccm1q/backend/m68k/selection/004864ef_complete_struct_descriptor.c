/* 004864ef complete_struct_descriptor (READ: struct_descriptor, 'not completely defined' when its size is zero) */
/* IDA 004864ef. With descriptor flag 0x40, the object name starts at +0x10 of the trailing descriptor-sized
 * record. The common form uses its own name field. */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern _UNKNOWN ccm1q_ref_004b4bd4 __asm__("DAT_004b4bd4");
extern _DWORD __cdecl describe_type_text(SdsTypeHeaderCandidate *) __asm__("FUN_00474ab0");
extern int __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_not_completely_defined[] __asm__("s_%s_'%s'_not_completely_defined_004b4a98");
SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");

SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header)
{
  int type_name; // eax
  unsigned __int8 *descriptor_name; // [esp+Ch] [ebp-Ch]
  SdsTypeDescriptorCandidate *descriptor; // [esp+14h] [ebp-4h]

  descriptor = struct_descriptor(type_header);
  if ( !descriptor->size_04 )
  {
    if ( (descriptor->flags_08 & 0x40) != 0 )
      descriptor_name = &descriptor[1].unknown_0c[4];
    else
      descriptor_name = (unsigned __int8 *)&ccm1q_ref_004b4bd4;
    type_name = describe_type_text(&descriptor->alias_type_18);
    report_error_with_two_texts(str_not_completely_defined, type_name, (int)descriptor_name);
  }
  return descriptor;
}
