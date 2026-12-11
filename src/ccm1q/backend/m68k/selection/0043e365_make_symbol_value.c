/* 0043e365 make_symbol_value (READ: the indirection of a symbol reference (make_symbol_reference)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl make_symbol_reference(int, int, int) __asm__("FUN_0043e392");
extern _DWORD __cdecl make_indirection(int) __asm__("FUN_0048b806");
int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset) __asm__("FUN_0043e365");

int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset)
{
  int reference; // eax

  reference = make_symbol_reference(symbol, reference_type, reference_offset);
  return make_indirection(reference);
}
