/* 004348a4 add_member_symbol (READ: a member symbol (class 98) named identifier_text, its type (+0x18) the header copied, flags or-ed; a member already found (find_member_record) the "member redefined" error; C++ (opt_50) by 004308cc and 0041ceb1) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char) __asm__("FUN_004308cc");
extern _DWORD __cdecl find_member_record(SdsNominalRecordCandidate *cursor) __asm__("FUN_0047b7fc");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_member_redefined[] __asm__("s_member_'%s'_redefined_004a5bb8");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl cxx_declare_nested_type(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_0041ceb1");
int __cdecl add_member_symbol(SdsNominalRecordCandidate *owner_record, SdsTypeHeaderCandidate *member_type, int member_flags) __asm__("FUN_004348a4");

int __cdecl add_member_symbol(SdsNominalRecordCandidate *owner_record, SdsTypeHeaderCandidate *member_type, int member_flags)
{
  int member_address; // [esp+Ch] [ebp-8h]
  int symbol_address; // [esp+10h] [ebp-4h] BYREF

  if ( opt_50_dialect )
    symbol_address = (int)cxx_find_nested_tag(owner_record, 0);
  else
    symbol_address = find_member_record(owner_record);
  if ( symbol_address )
    report_error_with_text(str_member_redefined, (int)&identifier_text);
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  member_address = *ccm_create_internal_symbol(&symbol_address, &identifier_text, 98, 0);
  copy_words8((_DWORD *)(member_address + 24), member_type);
  if ( member_flags )
    *(_DWORD *)(member_address + 8) |= member_flags;
  if ( opt_50_dialect )
    cxx_declare_nested_type(member_type, 1);
  return symbol_address;
}
