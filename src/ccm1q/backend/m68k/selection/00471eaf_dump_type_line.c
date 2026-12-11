/* 00471eaf dump_type_line (READ: prints ";   ", the header address and "%-15s%*s%s%s" of its class, flag word, c/v qualifiers and a name) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern _DWORD __cdecl hex_text_slot_a(SdsDerivationEntryCandidate *) __asm__("FUN_00472011");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char ccm1q_ref_004ad1e4[] __asm__("DAT_004ad1e4");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char ccm1q_ref_004ad1ec[] __asm__("DAT_004ad1ec");
extern char ccm1q_ref_004ad1f0[] __asm__("DAT_004ad1f0");
extern char ccm1q_ref_004ad1f4[] __asm__("DAT_004ad1f4");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern char ccm1q_ref_004ad1f8[] __asm__("DAT_004ad1f8");
extern char str_s_004ad20c[] __asm__("s_%-15s%*s%s%s_004ad20c");
extern char ccm1q_ref_004ad208[] __asm__("DAT_004ad208");
extern char ccm1q_ref_004ad1fc[] __asm__("DAT_004ad1fc");
extern char ccm1q_ref_004ad200[4] __asm__("DAT_004ad200");
extern char ccm1q_ref_004ad204[4] __asm__("DAT_004ad204");
int __cdecl dump_type_line(SdsTypeHeaderCandidate *type_header, int indent, FILE *stream, const char *symbol_name) __asm__("FUN_00471eaf");

int __cdecl dump_type_line(SdsTypeHeaderCandidate *type_header, int indent, FILE *stream, const char *symbol_name)
{
  int type_class; // eax
  char *class_text; // [esp+10h] [ebp-18h]
  char *slot_text; // [esp+10h] [ebp-18h]
  char line[20]; // [esp+14h] [ebp-14h] BYREF

  type_class = backend_type_class(type_header);
  class_text = (char *)hex_text_slot_a(type_class);
  lib_fprintf(stream, ccm1q_ref_004ad1e4);
  print_hex_word(stream, (int)type_header);
  lib_strcpy(line, class_text);
  if ( (*(_WORD *)&type_header[1].kind_qualifiers & 4) != 0 )
  {
    lib_strcat(line, ccm1q_ref_004ad1ec);
    slot_text = (char *)hex_text_slot_a(type_header[5].derivation_table);
    lib_strcat(line, slot_text);
    lib_strcat(line, ccm1q_ref_004ad1f0);
  }
  if ( ccm_qualifier_test(type_header, 0x40u, 1u) )
    lib_strcat(line, ccm1q_ref_004ad1f4);
  if ( ccm_qualifier_test(type_header, 0x80u, 2u) )
    lib_strcat(line, ccm1q_ref_004ad1f8);
  if ( symbol_name )
    return lib_fprintf(
             stream,
             str_s_004ad20c,
             line,
             indent + 1,
             ccm1q_ref_004ad208,
             symbol_name,
             &ccm1q_ref_004ad1fc[(ccm1q_ref_004ad200 - ccm1q_ref_004ad1fc) & ((symbol_name != nullptr) - 1)]);
  else
    return lib_fprintf(stream, str_s_004ad20c, line, indent + 1, ccm1q_ref_004ad208, ccm1q_ref_004ad204, ccm1q_ref_004ad200);
}
