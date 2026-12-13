#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int poll_break();
extern int poll_break_counter;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_assigning_to_a_variable_declared[];
extern int __cdecl report_message_0x12(char *Source);
extern int const_assignment_allowed;
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern unsigned int __cdecl find_flagged_symbol(unsigned int, int *, int);
int __cdecl check_const_assignments(int tree);

int __cdecl check_const_assignments(int tree)
{
  int found;
  int tree_opcode_code;
  int flagged_symbol;

  if ( (unsigned int)++poll_break_counter >= 0xA )
    poll_break();
  if ( !tree )
    return 0;
  tree_opcode_code = *(char *)(tree + 10);
  if ( (backend_opcode_class_flags[tree_opcode_code] & EXPR_CLASS_LEAF) == 0 )
  {
    check_const_assignments(*(unsigned int *)(tree + 16));
    if ( (backend_opcode_class_flags[tree_opcode_code] & EXPR_CLASS_ASSIGNMENT) != 0 )
    {
      if ( !const_assignment_allowed && ccm_qualifier_test(*(SdsTypeHeader **)(tree + 28), 0x40u, 1u) )
      {
        if ( compiler_options.dialect )
          ccm_raw_template_message(str_assigning_to_a_variable_declared);
        else
          report_message_0x12(str_assigning_to_a_variable_declared);
      }
      const_assignment_allowed = 0;
      check_const_assignments(*(unsigned int *)(tree + 32));
      found = find_flagged_symbol(*(unsigned int *)(tree + 28), &flagged_symbol, 256);
      if ( found >= 0 )
      {
        if ( found <= 1 )
        {
          check_const_assignments(*(unsigned int *)(tree + 28));
        }
        else if ( found == 2 )
        {
          *(unsigned int *)(flagged_symbol + 8) |= 0x4000u;
        }
      }
    }
    else
    {
      const_assignment_allowed = 0;
      check_const_assignments(*(unsigned int *)(tree + 28));
      if ( (backend_opcode_class_flags[tree_opcode_code] & EXPR_CLASS_UNARY) == 0 )
        check_const_assignments(*(unsigned int *)(tree + 32));
      if ( tree_opcode_code == 96 || tree_opcode_code == 97 )
        check_const_assignments(*(unsigned int *)(tree + 36));
    }
  }
  return tree;
}
