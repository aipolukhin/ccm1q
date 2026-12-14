#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "driver_diagnostics.h"
#include "record_copy.h"
#include "options_file.h"
#include "symbol_kinds.h"

SdsSymbol *cxx_find_nested_tag(SdsSymbol *cursor, char);
extern char str_member_redefined[];
extern char identifier_text;
int listing_note_label(char *Buffer, int);
extern char listing_open;
void cxx_declare_nested_type(SdsTypeHeader *type_header, int);
SdsSymbol *add_member_symbol(SdsSymbol *owner_record, SdsTypeHeader *member_type, int member_flags)
{
  SdsSymbol *member;
  SdsSymbol *existing;

  if ( compiler_options.dialect )
    existing = cxx_find_nested_tag(owner_record, 0);
  else
    existing = find_member_record(owner_record);
  if ( existing )
    report_error_with_text(str_member_redefined, (int)&identifier_text);
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  member = ccm_create_internal_symbol(&identifier_text, SDS_SYMBOL_MEMBER, 0);
  copy_type_header(&member->type_header, member_type);
  if ( member_flags )
    member->flags |= member_flags;
  if ( compiler_options.dialect )
    cxx_declare_nested_type(member_type, 1);
  return member;
}
