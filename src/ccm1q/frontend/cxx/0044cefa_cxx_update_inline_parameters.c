/* 0044cefa cxx_update_inline_parameters (READ: IDA. Pairs the old and new formal records and remaps references in the saved inline body. The only caller discards the original incidental EAX result.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_004870a2");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_cxxinlargs[] __asm__("s_cxxinlargs_004a75dc");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int) __asm__("FUN_004320d0");
extern const SdsNameListBlock *cxx_inline_fragments __asm__("DAT_004bd618");
extern int cxx_saved_inline_count __asm__("DAT_004bd61c");
extern void __cdecl cxx_remap_inline_parameter_nodes(SdsNodeCandidate *, SdsNominalRecordCandidate *const *, SdsNominalRecordCandidate *const *, int) __asm__("FUN_0044cfde");
void __cdecl cxx_update_inline_parameters(int inline_index, SdsNominalRecordCandidate *old_parameters, SdsNominalRecordCandidate *new_parameters) __asm__("FUN_0044cefa");

void __cdecl cxx_update_inline_parameters(int inline_index, SdsNominalRecordCandidate *old_parameters, SdsNominalRecordCandidate *new_parameters)
{
  SdsNominalRecordCandidate *old_slots[8];
  SdsNominalRecordCandidate *new_slots[8];
  int old_count = 0;
  int new_count = 0;

  while ( (*next_parameter_record(&old_parameters, &old_parameters))->record_class_14 != 's' )
    old_slots[old_count++] = old_parameters;
  while ( (*next_parameter_record(&new_parameters, &new_parameters))->record_class_14 != 's' )
    new_slots[new_count++] = new_parameters;
  if ( old_count != new_count )
    ccm_template_error(str_cxxinlargs);

  SdsNodeCandidate *root = (SdsNodeCandidate *)get_compiler_list_entry(cxx_inline_fragments, inline_index, cxx_saved_inline_count, 0);
  cxx_remap_inline_parameter_nodes(root, old_slots, new_slots, new_count);
}
