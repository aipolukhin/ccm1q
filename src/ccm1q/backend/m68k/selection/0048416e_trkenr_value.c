/* 0048416e trkenr_value (BINARY_TAG: "trkenr" internal error for a non-register node; ";trkenr: r=%s, rdmem=%d, used=%l" under opt_64; the clone of the first reuse entry of the register with a compatible type (named trkenr_value: the bare tag is a word of the opt_64 format string)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_trkenr[] __asm__("s_trkenr_004b4a1c");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int __cdecl types_compatible(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00489a91");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_trkenr_r_rdmem_used[] __asm__("s_;trkenr:_r=%s,_rdmem=%d,_used=%l_004b4a24");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern void __cdecl dump_assembly_expression(const SdsNodeCandidate *) __asm__("FUN_004712e3");
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
extern char opt_64 __asm__("DAT_004be6a4");
extern SdsNodeCandidate *__cdecl backend_clone_expression_form(_DWORD *a1, int a2) __asm__("FUN_004215d8");
SdsNodeCandidate *__cdecl trkenr_value(int register_node) __asm__("FUN_0048416e");

SdsNodeCandidate *__cdecl trkenr_value(int register_node)
{
  SdsNodeCandidate *clone; // [esp+Ch] [ebp-1Ch]
  SdsReuseEntryCandidate *found_entry; // [esp+10h] [ebp-18h]
  SdsTypeHeaderCandidate node_type; // [esp+14h] [ebp-14h] BYREF
  SdsReuseEntryCandidate *entry; // [esp+1Ch] [ebp-Ch]
  _DWORD *node_words; // [esp+20h] [ebp-8h]
  int node_register; // [esp+24h] [ebp-4h]

  node_words = (_DWORD *)register_node;
  if ( *(_BYTE *)(register_node + 10) != 10 )
    ccm_template_error(str_trkenr);
  node_register = node_words[7];
  copy_words8(&node_type, node_words);
  for ( entry = reuse_entries; ; entry = entry->next )
  {
    if ( !entry )
      return nullptr;
    found_entry = entry;
    if ( entry->register_id == node_register && entry->expression->opcode != 10 && types_compatible(&node_type, &entry->expression->type_header) )
      break;
  }
  if ( opt_64 )
  {
    lib_fprintf(asm_output, str_trkenr_r_rdmem_used, (&register_names)[found_entry->register_id], found_entry->memory_class, found_entry->dependency_mask);
    dump_assembly_expression(found_entry->expression);
    flush_stream(asm_output);
  }
  clone = backend_clone_expression_form(&found_entry->expression->type_header.kind_qualifiers, 1);
  if ( clone )
    copy_words8(clone, &node_type);
  return clone;
}
