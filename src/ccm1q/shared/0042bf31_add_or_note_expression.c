/* 0042bf31 add_or_note_expression (READ: an expression added as a statement (add_statement_expression), or in a scan-only pass noted once) */
#include "ccm1q_raw.h"
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
extern int single_expression_record __asm__("DAT_004be7e4");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern int home_frames_off __asm__("DAT_004be754");
void __cdecl add_or_note_expression(int statement_tree) __asm__("FUN_0042bf31");

void __cdecl add_or_note_expression(int statement_tree)
{
  if ( home_frames_off )
  {
    if ( !statement_kinds_seen )
      append_expression_sequence((SdsNodeCandidate **)&single_expression_record, (SdsNodeCandidate *)statement_tree);
  }
  else
  {
    add_statement_expression(statement_tree);
  }
}
