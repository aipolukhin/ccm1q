/* 00484304 track_register_expression (READ: trkadd and ccm_bind_special_temporary pass a register and the expression it now holds; non-volatile non-bit-field expressions are recorded for the register (004845e0) with the reuse entries of the same register and size (or the pointed expression of an indirection) aliased to it) */
#include "ccm1q_raw.h"
extern int __cdecl reads_volatile(int) __asm__("FUN_00485fd4");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern int __cdecl sizeof_units(_BYTE *) __asm__("FUN_0048656a");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int __cdecl trkreg(int, int, int, char, int) __asm__("FUN_004845e0");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int registers_taken __asm__("DAT_004bdc24");
extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern _DWORD __cdecl make_pointer_type(_DWORD *, _DWORD *) __asm__("FUN_00486adc");
extern int __cdecl backend_type_class(_BYTE *) __asm__("FUN_00486135");
extern int __cdecl alias_class_merge(int a1, int a2) __asm__("FUN_004840bc");
extern BOOL __cdecl types_compatible(_BYTE *, _BYTE *) __asm__("FUN_00489a91");
unsigned int __cdecl track_register_expression(int tracked_register, int tracked_expression) __asm__("FUN_00484304");

unsigned int __cdecl track_register_expression(int tracked_register, int tracked_expression)
{
  unsigned int result; // eax
  _DWORD pointer_type[2]; // [esp+Ch] [ebp-30h] BYREF
  int alias_class; // [esp+14h] [ebp-28h]
  _DWORD *aliased_entry_copy; // [esp+18h] [ebp-24h]
  _DWORD pointed_type[2]; // [esp+1Ch] [ebp-20h] BYREF
  int pointer_register; // [esp+24h] [ebp-18h]
  int expression_size; // [esp+28h] [ebp-14h]
  int expression_register; // [esp+2Ch] [ebp-10h]
  _DWORD *entry; // [esp+30h] [ebp-Ch]
  _DWORD *next_entry; // [esp+34h] [ebp-8h]
  _BYTE *aliased_indirection; // [esp+38h] [ebp-4h]

  result = reads_volatile(tracked_expression);
  if ( result )
    return result;
  result = header_is_bit_field((_BYTE *)tracked_expression);
  if ( result )
    return result;
  if ( *(_BYTE *)(tracked_expression + 10) == 10 )
  {
    expression_register = *(_DWORD *)(tracked_expression + 28);
    if ( !ccm_internal_stack_adjustment || (result = register_masks[expression_register], (result & ccm_internal_stack_adjustment) == 0) )
    {
      expression_size = sizeof_units((_BYTE *)tracked_expression);
      next_entry = (_DWORD *)reuse_entries;
      while ( next_entry )
      {
        entry = next_entry;
        next_entry = (_DWORD *)*next_entry;
        if ( *((__int16 *)entry + 4) == expression_register && sizeof_units((_BYTE *)entry[3]) == expression_size )
          trkreg(tracked_register, entry[3], 0, *((_BYTE *)entry + 10), entry[4]);
      }
      if ( (register_masks[tracked_register] & registers_taken) != 0 )
      {
        *(_DWORD *)(tracked_expression + 28) = tracked_register;
        trkreg(expression_register, tracked_expression, 1, 0, 0);
        *(_DWORD *)(tracked_expression + 28) = expression_register;
      }
      result = register_masks[expression_register];
      if ( (result & registers_taken) != 0 )
        return trkreg(tracked_register, tracked_expression, 1, 0, 0);
    }
  }
  else
  {
    if ( *(_BYTE *)(tracked_expression + 10) != 19 || *(_BYTE *)(*(_DWORD *)(tracked_expression + 28) + 10) != 10 )
      return trkreg(tracked_register, tracked_expression, 1, 0, 0);
    pointer_register = *(_DWORD *)(*(_DWORD *)(tracked_expression + 28) + 28);
    copy_words8(pointed_type, *(_DWORD **)(tracked_expression + 28));
    next_entry = (_DWORD *)reuse_entries;
    while ( next_entry )
    {
      entry = next_entry;
      next_entry = (_DWORD *)*next_entry;
      if ( *((__int16 *)entry + 4) == pointer_register && types_compatible(pointed_type, (_BYTE *)entry[3]) )
      {
        aliased_entry_copy = backend_copy_expression_node((const void *)entry[3]);
        make_pointer_type(pointed_type, pointer_type);
        copy_words8(aliased_entry_copy, pointer_type);
        aliased_indirection = backend_copy_expression_node((const void *)tracked_expression);
        *((_DWORD *)aliased_indirection + 7) = aliased_entry_copy;
        if ( (*((_WORD *)aliased_indirection + 4) & 3) != 0 || (*((_WORD *)aliased_indirection + 4) & 4) == 0 )
          alias_class = backend_type_class(aliased_indirection);
        else
          alias_class = *((_DWORD *)aliased_indirection + 11);
        alias_class = alias_class_merge(*((char *)entry + 10), alias_class);
        trkreg(tracked_register, (int)aliased_indirection, 0, alias_class, entry[4]);
      }
    }
    result = register_masks[pointer_register];
    if ( (result & registers_taken) != 0 )
      return trkreg(tracked_register, tracked_expression, 1, 0, 0);
  }
  return result;
}
