/* 00483bfc invalidate_reuse_of (READ: strings invexp1: the reuse entries whose expression holds the given one removed) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_invexp1_en[] __asm__("s_invexp1(_en_=_004b4998");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004b49a8[] __asm__("DAT_004b49a8");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_37 __asm__("DAT_004be677");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern char str_invexp1[] __asm__("s_invexp1_-->_%s_004b49ac");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");
extern int __cdecl count_expression_occurrences(SdsNodeCandidate *node, int a2) __asm__("FUN_00420b3b");
SdsReuseEntryCandidate *__cdecl invalidate_reuse_of(int invalid_expression) __asm__("FUN_00483bfc");

SdsReuseEntryCandidate *__cdecl invalidate_reuse_of(int invalid_expression)
{
  SdsReuseEntryCandidate *result; // eax
  SdsReuseEntryCandidate *next; // [esp+Ch] [ebp-Ch]
  SdsReuseEntryCandidate *entry; // [esp+14h] [ebp-4h]

  if ( opt_37 )
  {
    lib_printf(str_invexp1_en);
    print_hex_word(&debug_output_file, invalid_expression);
    lib_printf(ccm1q_ref_004b49a8);
    dump_expression_node(invalid_expression);
  }
  result = reuse_entries;
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( count_expression_occurrences(entry->expression, invalid_expression) )
    {
      if ( opt_37 )
        lib_printf(str_invexp1, (&register_names)[entry->register_id]);
      reuse_list_remove(&reuse_entries, entry);
    }
    result = next;
  }
  return result;
}
