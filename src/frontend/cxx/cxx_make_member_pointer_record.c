#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int *__cdecl new_scoped_symbol(int *, char *, char);
extern char cxx_member_pointer_record_name[];
extern short push_new_scope(void);
extern char *__cdecl lib_strcpy(char *, const char *);
extern char identifier_text;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl add_member_symbol(SdsSymbol *, SdsTypeHeader *, int)
;
extern int __cdecl allocate_member_offset(int *, SdsTypeHeader *, int, void **);
extern void advance_scope_stack(void);
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int);
extern char cxx_member_pointer_end_name[];
extern int *__cdecl allocate_derivation_table(int *, short);
SdsDerivationEntry *__cdecl cxx_make_member_pointer_record(
    SdsTypeHeader *const *, const char *const *, int);

SdsDerivationEntry *__cdecl cxx_make_member_pointer_record(
    SdsTypeHeader *const *field_types, const char *const *field_names, int field_count)
{
  int record_address;
  int byte_count = 0;
  SdsSymbol *record = (SdsSymbol *)
      *new_scoped_symbol(&record_address, cxx_member_pointer_record_name, SDS_SYMBOL_STRUCT_TAG);
  record->flags |= 0x88u;
  push_new_scope();

  for (int field = 0; field < field_count; ++field)
  {
    SdsTypeHeader member_type;
    lib_strcpy(&identifier_text, field_names[field]);
    copy_words8((unsigned int *)&member_type, (unsigned int *)field_types[field]);
    SdsSymbol *member = (SdsSymbol *)
        add_member_symbol((SdsSymbol *)record_address, &member_type, 0);
    int byte_offset = allocate_member_offset(&byte_count, &member_type, 5, 0);
    member->payload = byte_offset;
    member->flags |= 8u;
  }
  advance_scope_stack();

  int end_address;
  SdsSymbol *end = (SdsSymbol *)
      *ccm_create_internal_symbol(&end_address, cxx_member_pointer_end_name, SDS_SYMBOL_STRUCT_END, 0);
  end->payload = 0;
  end->flags |= 8u;
  /* The aggregate record uses the word at offset 4 for its size. */
  ((SdsSymbol *)record_address)->payload = byte_count;

  int table_address;
  allocate_derivation_table(&table_address, 1);
  SdsDerivationEntry *derivation = (SdsDerivationEntry *)table_address;
  derivation->kind_or_flags = 0;
  derivation->polymorphic_payload = record_address;
  return derivation;
}
