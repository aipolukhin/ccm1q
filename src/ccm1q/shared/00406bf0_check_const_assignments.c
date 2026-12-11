/* 00406bf0 check_const_assignments (READ: an expression tree walked: an assignment to a const-declared variable reported (DAT_004be884 the exemption), stores and their uses marked (00406dae)) */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_assigning_to_a_variable_declared[] __asm__("s_assigning_to_a_variable_declared_004a1760");
extern int __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int const_assignment_allowed __asm__("DAT_004be884");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern _DWORD __cdecl find_flagged_symbol(_DWORD, int *, int) __asm__("FUN_00406dae");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl check_const_assignments(int tree) __asm__("FUN_00406bf0");

int __cdecl check_const_assignments(int tree)
{
  int found; // [esp+Ch] [ebp-Ch]
  int tree_opcode_code; // [esp+10h] [ebp-8h]
  int flagged_symbol; // [esp+14h] [ebp-4h] BYREF

  if ( (unsigned int)++poll_break_counter >= 0xA )
    poll_break();
  if ( !tree )
    return 0;
  tree_opcode_code = *(char *)(tree + 10);
  if ( (backend_opcode_class_flags[tree_opcode_code] & 0x10) == 0 )
  {
    check_const_assignments(*(_DWORD *)(tree + 16));
    if ( (backend_opcode_class_flags[tree_opcode_code] & 4) != 0 )
    {
      if ( !const_assignment_allowed && ccm_qualifier_test(*(SdsTypeHeaderCandidate **)(tree + 28), 0x40u, 1u) )
      {
        if ( opt_50_dialect )
          ccm_raw_template_message(str_assigning_to_a_variable_declared);
        else
          report_message_0x12(str_assigning_to_a_variable_declared);
      }
      const_assignment_allowed = 0;
      check_const_assignments(*(_DWORD *)(tree + 32));
      found = find_flagged_symbol(*(_DWORD *)(tree + 28), &flagged_symbol, 256);
      if ( found >= 0 )
      {
        if ( found <= 1 )
        {
          check_const_assignments(*(_DWORD *)(tree + 28));
        }
        else if ( found == 2 )
        {
          *(_DWORD *)(flagged_symbol + 8) |= 0x4000u;
        }
      }
    }
    else
    {
      const_assignment_allowed = 0;
      check_const_assignments(*(_DWORD *)(tree + 28));
      if ( (backend_opcode_class_flags[tree_opcode_code] & 0x20) == 0 )
        check_const_assignments(*(_DWORD *)(tree + 32));
      if ( tree_opcode_code == 96 || tree_opcode_code == 97 )
        check_const_assignments(*(_DWORD *)(tree + 36));
    }
  }
  return tree;
}
