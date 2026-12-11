/* 004835cf reuse_list_push (READ: a reuse entry pushed at a list head (with opt_64 a ";Adding:" note and the expression dump)) */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_adding_r_rdmem_used[] __asm__("s_;Adding:_r=%s,_rdmem=%d,_used=%l_004b48c8");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern void __cdecl dump_assembly_expression(const SdsNodeCandidate *) __asm__("FUN_004712e3");
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
extern char opt_64 __asm__("DAT_004be6a4");
SdsReuseEntryCandidate *__cdecl reuse_list_push(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_004835cf");

SdsReuseEntryCandidate *__cdecl reuse_list_push(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry)
{
  if ( opt_64 )
  {
    lib_fprintf(
      asm_output,
      str_adding_r_rdmem_used,
      (&register_names)[entry->register_id],
      entry->memory_class,
      entry->dependency_mask);
    dump_assembly_expression(entry->expression);
    flush_stream(asm_output);
  }
  entry->previous = nullptr;
  entry->next = *head;
  if ( *head )
    (*head)->previous = entry;
  *head = entry;
  return entry;
}
