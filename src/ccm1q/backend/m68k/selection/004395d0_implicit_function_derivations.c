/* 004395d0 implicit_function_derivations (READ: the derivation table of an implicitly declared function int f() (parse_postfix_expression, an undeclared name before "("): the cached table (DAT_004b7fc8) unless stack_top_mode; else a table of one entry (allocate_derivation_table 1) of kind 2 (a function) whose parameter scope is begin_parameter_scope(0), cached when stack_top_mode is 0. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int implicit_derivations_cache __asm__("DAT_004b7fc8");
extern int stack_top_mode() __asm__("FUN_004549f5");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl begin_parameter_scope(SdsNominalRecordCandidate *) __asm__("FUN_00437afd");
_DWORD *implicit_function_derivations() __asm__("FUN_004395d0");

_DWORD *implicit_function_derivations()
{
  _DWORD *entry; // [esp+Ch] [ebp-8h]
  _DWORD *table; // [esp+10h] [ebp-4h] BYREF

  if ( implicit_derivations_cache && !stack_top_mode() )
    return (_DWORD *)implicit_derivations_cache;
  allocate_derivation_table((int *)&table, 1);
  entry = table;
  *table = 2;
  entry[1] = begin_parameter_scope(nullptr);
  if ( !stack_top_mode() )
    implicit_derivations_cache = (int)table;
  return table;
}
