#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char);
extern unsigned int __cdecl find_member_record(SdsSymbol *cursor);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_member_redefined[];
extern char identifier_text;
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl cxx_declare_nested_type(SdsTypeHeader *type_header, int);
int __cdecl add_member_symbol(SdsSymbol *owner_record, SdsTypeHeader *member_type, int member_flags);

int __cdecl add_member_symbol(SdsSymbol *owner_record, SdsTypeHeader *member_type, int member_flags)
{
  int member_address;
  int symbol_address;

  if ( compiler_options.dialect )
    symbol_address = (int)cxx_find_nested_tag(owner_record, 0);
  else
    symbol_address = find_member_record(owner_record);
  if ( symbol_address )
    report_error_with_text(str_member_redefined, (int)&identifier_text);
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  member_address = *ccm_create_internal_symbol(&symbol_address, &identifier_text, SDS_SYMBOL_MEMBER, 0);
  copy_words8((unsigned int *)(member_address + 24), member_type);
  if ( member_flags )
    *(unsigned int *)(member_address + 8) |= member_flags;
  if ( compiler_options.dialect )
    cxx_declare_nested_type(member_type, 1);
  return symbol_address;
}
