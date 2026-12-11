/* 00402b7c record_allocation (BINARY_TAG: prints "Allocating: ... , reg=%s / , offset=%ld" under opt_5b; sets the binding's +0x30 bit 1, class +0x5c, value +0x58 and appends it (00402c33)) */
#include "ccm1q_raw.h"
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_allocating[] __asm__("s_Allocating:_004a1470");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_reg[] __asm__("s_,_reg=%s_004a1480");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern char str_offset[] __asm__("s_,_offset=%ld_004a148c");
extern int __cdecl append_allocation(int) __asm__("FUN_00402c33");
int __cdecl record_allocation(int binding, char binding_class, int binding_value) __asm__("FUN_00402b7c");

int __cdecl record_allocation(int binding, char binding_class, int binding_value)
{
  int result; // eax

  result = opt_5b_function_dump;
  if ( opt_5b_function_dump )
  {
    lib_printf(str_allocating);
    print_hex_word(&debug_output_file, binding);
    if ( binding_class == 97 )
      result = lib_printf(str_reg, (&register_names)[binding_value]);
    else
      result = lib_printf(str_offset, binding_value);
  }
  if ( binding )
  {
    *(_BYTE *)(binding + 48) |= 1u;
    *(_BYTE *)(binding + 92) = binding_class;
    *(_DWORD *)(binding + 88) = binding_value;
    return append_allocation(binding);
  }
  return result;
}
