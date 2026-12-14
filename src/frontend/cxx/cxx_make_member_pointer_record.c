#include "compiler_abi.h"
#include "declarator_types.h"
#include "symbol_lookup.h"
#include "type_queries.h"
#include "record_copy.h"
#include "symbol_kinds.h"

extern char cxx_member_pointer_record_name[];
short push_new_scope(void);
char *lib_strcpy(char *, const char *);
extern char identifier_text;
void advance_scope_stack(void);
extern char cxx_member_pointer_end_name[];
SdsDerivationEntry *cxx_make_member_pointer_record(
    SdsTypeHeader *const *, const char *const *, int);

SdsDerivationEntry *cxx_make_member_pointer_record(
    SdsTypeHeader *const *field_types, const char *const *field_names, int field_count)
{
  int byte_count = 0;
  SdsSymbol *record = new_scoped_symbol(cxx_member_pointer_record_name, SDS_SYMBOL_STRUCT_TAG);
  record->flags |= 0x88u;
  push_new_scope();

  for (int field = 0; field < field_count; ++field)
  {
    SdsTypeHeader member_type;
    lib_strcpy(&identifier_text, field_names[field]);
    copy_type_header(&member_type, (unsigned int *)field_types[field]);
    SdsSymbol *member = add_member_symbol(record, &member_type, 0);
    int byte_offset = allocate_member_offset(&byte_count, &member_type, SDS_LAYOUT_STRUCT_MEMBER, 0);
    member->payload = byte_offset;
    member->flags |= 8u;
  }
  advance_scope_stack();

  SdsSymbol *end =
      ccm_create_internal_symbol(cxx_member_pointer_end_name, SDS_SYMBOL_STRUCT_END, 0);
  end->payload = 0;
  end->flags |= 8u;
  record->payload = byte_count;

  SdsDerivationEntry *derivation = allocate_derivation_table(1);
  derivation->kind_or_flags = 0;
  derivation->polymorphic_payload = (unsigned int)record;
  return derivation;
}
