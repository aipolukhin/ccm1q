/* 0048b806 make_indirection (READ: unary token 7 (*); "cannot access zero sized object") */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl ccm_header_base_step(int, int) __asm__("FUN_00486a80");
extern _DWORD __cdecl make_unary_node(char, _BYTE *, _BYTE *) __asm__("FUN_0040b670");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_access_zero_sized_object[] __asm__("s_cannot_access_zero_sized_object_004b4ff8");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl ccm_derivation_kind(int) __asm__("FUN_004856d0");
extern char opt_50_dialect __asm__("DAT_004be690");
extern _DWORD __cdecl is_struct_or_union_type(_BYTE *) __asm__("FUN_0042f647");
extern int __cdecl sizeof_units(_BYTE *) __asm__("FUN_0048656a");
extern char str_need_pointer_operand_for_o_004b4fd0[] __asm__("s_need_pointer_operand_for_*,_->,_o_004b4fd0");
extern BOOL __cdecl header_is_pointer(int) __asm__("FUN_00485bb3");
int __cdecl make_indirection(_BYTE *operand) __asm__("FUN_0048b806");

int __cdecl make_indirection(_BYTE *operand)
{
  _BYTE pointee_type[8]; // [esp+Ch] [ebp-Ch] BYREF
  _BYTE *pointer_header; // [esp+14h] [ebp-4h]
  _BYTE *pointer_operand; // [esp+20h] [ebp+8h]

  pointer_operand = decay_operand(operand);
  pointer_header = pointer_operand;
  if ( header_is_pointer((int)pointer_operand) )
  {
    ccm_header_base_step((int)pointer_header, (int)pointee_type);
    if ( ccm_derivation_kind((int)pointee_type) || opt_50_dialect && is_struct_or_union_type(pointee_type) || sizeof_units(pointee_type) )
    {
      return make_unary_node(19, pointer_operand, pointee_type);
    }
    else
    {
      ccm_raw_template_message(str_cannot_access_zero_sized_object);
      return make_int_constant(0);
    }
  }
  else
  {
    ccm_raw_template_message(str_need_pointer_operand_for_o_004b4fd0);
    return make_int_constant(0);
  }
}
